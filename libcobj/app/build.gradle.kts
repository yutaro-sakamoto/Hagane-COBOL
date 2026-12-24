import com.github.jengelman.gradle.plugins.shadow.tasks.ShadowJar
import com.vanniktech.maven.publish.JavaLibrary
import com.vanniktech.maven.publish.JavadocJar
import com.vanniktech.maven.publish.SourcesJar
import org.cyclonedx.Version as CycloneDxVersion
import org.cyclonedx.model.Component

plugins {
    application
    id("com.gradleup.shadow") version "9.6.1"
    id("com.diffplug.spotless") version "8.12.0"
    id("java")
    id("com.vanniktech.maven.publish") version "0.37.0"
    pmd
    id("com.github.spotbugs") version "6.5.15"
    jacoco
    id("org.cyclonedx.bom") version "3.6.1"
}

repositories {
    mavenCentral()
}

// The version of libcobj published to Maven Central and GitHub Packages.
// The release workflow checks that it matches the pushed tag (v<version>).
val libcobjVersion = "2.0.0"

// The JDK that runs the unit tests. Gradle needs JDK 17 or later, but libcobj
// supports Java 11, so the CI (test-all, unit:libcobj) runs the tests on Java 11
// with `-PtestJavaHome=<Java 11 home>` (TEST_ALL_TEST_JAVA_HOME of test-all).
// Without it, the tests run on the JDK that runs Gradle. A relative path is
// resolved against libcobj/, where gradlew is. It expects the Unix layout
// (bin/java); the Windows workflows do not set it.
val testJavaHome = providers.gradleProperty("testJavaHome").filter { it.isNotBlank() }

// JUnit 6 needs Java 17 or later. With testJavaHome, which is there to test
// libcobj on Java 11, the unit tests are compiled for Java 11 and use JUnit 5,
// the last version that runs on it. They can use only the API that both
// versions have.
// The versions of JUnit 5 are not written as "group:name:version", so that
// Dependabot does not replace them with JUnit 6.
val junitJupiter = "org.junit.jupiter:junit-jupiter"
val junit5Version = "5.14.5"
val testJavaRelease = if (testJavaHome.isPresent) 11 else 17

// The Javadoc of libcobj is published in two languages.
// The comments in the source code are written in Japanese, and `javadoc` builds
// the Japanese version from them as they are. `javadocEn` builds the English
// version from a copy of the sources whose comments are replaced with the
// translations in libcobj/javadoc-i18n/en/ (see JavadocTranslator).
val javadocI18n: SourceSet = sourceSets.create("javadocI18n")
val javadocI18nTest: SourceSet = sourceSets.create("javadocI18nTest") {
    compileClasspath += javadocI18n.output + javadocI18n.compileClasspath
    runtimeClasspath += javadocI18n.output + javadocI18n.runtimeClasspath
}
val javadocTranslationsEn = rootProject.layout.projectDirectory.dir("javadoc-i18n/en")
val javadocSourcesEn = layout.buildDirectory.dir("javadoc-src/en")
val mainJavaDir: File = sourceSets.main.get().java.srcDirs.first()
// The root of the git repository, so that messages and GitHub annotations show
// paths relative to it.
val repositoryRoot: File = rootProject.projectDir.parentFile

// Paths on the website where each version of the Javadoc is published.
val javadocUrlEn = "/javadoc/libcobj/index.html"
val javadocUrlJa = "/ja/javadoc/libcobj/index.html"

// The script shared with the website. It points the language links at the same
// page in the other language, and chooses the language on the first visit.
val languageScript: File = repositoryRoot.resolve("website/public/language.js")

/**
 * The link to the other language. language.js replaces the href with the same
 * page in the other language. The link at the top is shown as a button in the
 * navigation bar, which stays visible while scrolling.
 */
fun languageLink(href: String, label: String, langCode: String, button: Boolean): String {
    val style =
        if (button) {
            "display:inline-block;margin-top:9px;padding:3px 10px;border:1px solid #fff;" +
                "border-radius:4px;color:#fff;font-size:14px;font-weight:bold;text-decoration:none;" +
                "text-transform:none"
        } else {
            "font-weight:bold"
        }
    // &#127760; is a globe. Screen readers skip it and read the label in its language.
    val text = if (button) "<span aria-hidden=\"true\">&#127760;</span> $label" else label
    return "<a class=\"language-switch\" href=\"$href\" lang=\"$langCode\"" +
        " hreflang=\"$langCode\" style=\"$style\">$text</a>"
}

fun StandardJavadocDocletOptions.configureLibcobjJavadoc(
    lang: String,
    otherLanguageHref: String,
    otherLanguageLabel: String,
    otherLanguageCode: String,
) {
    encoding = "UTF-8"
    docEncoding = "UTF-8"
    charSet = "UTF-8"
    locale = lang
    windowTitle = "libcobj API"
    docTitle = "libcobj API"
    header(languageLink(otherLanguageHref, otherLanguageLabel, otherLanguageCode, button = true))
    bottom(languageLink(otherLanguageHref, otherLanguageLabel, otherLanguageCode, button = false))
    // javadoc copies the file into script-dir/ and loads it on every page.
    addFileOption("-add-script", languageScript)
    // It seems that the following line does not work.
    addStringOption("Xdoclint:missing")
}

tasks {
    javadoc {
        inputs.file(languageScript)
        (options as StandardJavadocDocletOptions).configureLibcobjJavadoc(
            "ja_JP", javadocUrlEn, "English", "en")
    }

    val translateJavadocEn = register<JavaExec>("translateJavadocEn") {
        description = "Copies the sources of libcobj with the Javadoc comments translated into English."
        group = "documentation"
        classpath = javadocI18n.runtimeClasspath
        mainClass.set("org.haganecobol.javadoci18n.JavadocTranslator")
        inputs.dir(mainJavaDir)
        inputs.dir(javadocTranslationsEn).optional()
        outputs.dir(javadocSourcesEn)
        // Remove the copies of deleted source files.
        doFirst { delete(javadocSourcesEn) }
        args(
            "apply",
            "--source", mainJavaDir.absolutePath,
            "--translations", javadocTranslationsEn.asFile.absolutePath,
            "--output", javadocSourcesEn.get().asFile.absolutePath,
            "--repo-root", repositoryRoot.absolutePath)
    }

    register<Javadoc>("javadocEn") {
        description = "Generates the English Javadoc of libcobj into build/docs/javadoc-en."
        group = "documentation"
        source(translateJavadocEn)
        include("**/*.java")
        classpath = sourceSets.main.get().compileClasspath
        setDestinationDir(layout.buildDirectory.dir("docs/javadoc-en").get().asFile)
        inputs.file(languageScript)
        (options as StandardJavadocDocletOptions).configureLibcobjJavadoc(
            "en_US",
            // "日本語" as character references, so that the option file does not
            // depend on the platform encoding.
            javadocUrlJa,
            "&#26085;&#26412;&#35486;",
            "ja")
    }

    register<JavaExec>("syncJavadocTranslations") {
        description =
            "Updates libcobj/javadoc-i18n/en/ to match the Javadoc comments in the sources:" +
                " adds new Japanese texts (taking over translations found in other files)" +
                " and removes unused ones."
        group = "documentation"
        classpath = javadocI18n.runtimeClasspath
        mainClass.set("org.haganecobol.javadoci18n.JavadocTranslator")
        args(
            "sync",
            "--source", mainJavaDir.absolutePath,
            "--translations", javadocTranslationsEn.asFile.absolutePath)
    }

    register<JavaExec>("checkJavadocTranslations") {
        description =
            "Checks the English translations of the Javadoc. With -PfailOnMissingTranslation," +
                " also fails on untranslated texts and on translation files that" +
                " syncJavadocTranslations would change (as CI does)."
        group = "verification"
        classpath = javadocI18n.runtimeClasspath
        mainClass.set("org.haganecobol.javadoci18n.JavadocTranslator")
        val checkArgs =
            mutableListOf(
                "check",
                "--source", mainJavaDir.absolutePath,
                "--translations", javadocTranslationsEn.asFile.absolutePath,
                "--repo-root", repositoryRoot.absolutePath)
        if (project.hasProperty("failOnMissingTranslation")) {
            checkArgs.add("--fail-on-missing")
        }
        if (System.getenv("GITHUB_ACTIONS") == "true") {
            checkArgs.add("--github-actions")
        }
        args(checkArgs)
    }

    register<Test>("testJavadocI18n") {
        description = "Runs the unit tests of the Javadoc translation tool."
        group = "verification"
        testClassesDirs = javadocI18nTest.output.classesDirs
        classpath = javadocI18nTest.runtimeClasspath
        useJUnitPlatform()
        // The tests also run the tool on the real sources and translations.
        systemProperty("javadocI18n.sourceDir", mainJavaDir.absolutePath)
        systemProperty("javadocI18n.translationDir", javadocTranslationsEn.asFile.absolutePath)
        inputs.dir(mainJavaDir)
        inputs.dir(javadocTranslationsEn).optional()
        testLogging {
            events("failed")
            exceptionFormat = org.gradle.api.tasks.testing.logging.TestExceptionFormat.FULL
        }
    }

    // The JUnit rules of the PMD rule set are written for the tests of libcobj.
    // The tests of the translation tool are checked by testJavadocI18n itself.
    named("pmdJavadocI18nTest") { enabled = false }
    named("spotbugsJavadocI18nTest") { enabled = false }
    withType<JavaCompile>().configureEach {
        options.encoding = "UTF-8"
        // libcobj.jar runs on Java 11 and later. Gradle and its plugins need a
        // newer JDK to run (see README.md), so the JDK that builds libcobj is
        // not the one it targets. `release` (unlike sourceCompatibility and
        // targetCompatibility) also compiles against the Java 11 API, so a
        // call to an API added after Java 11 fails here instead of with
        // NoSuchMethodError on a Java 11 runtime. Gradle also records it as the
        // JVM version required by the artifact published to Maven Central.
        options.release.set(11)
    }

    // The tests are not part of libcobj.jar, and JUnit 6 needs Java 17.
    compileTestJava { options.release.set(testJavaRelease) }
    named<JavaCompile>("compileJavadocI18nTestJava") { options.release.set(17) }
}

dependencies {
    implementation("com.google.guava:guava:33.8.0-jre")
    implementation("org.xerial:sqlite-jdbc:3.55.0.0")
    implementation("commons-cli:commons-cli:1.11.0")
    if (testJavaHome.isPresent) {
        testImplementation("$junitJupiter:$junit5Version")
    } else {
        testImplementation("org.junit.jupiter:junit-jupiter:6.1.3")
    }
    testRuntimeOnly("org.junit.platform:junit-platform-launcher")
    testImplementation("org.testcontainers:testcontainers:2.0.5")
    testImplementation("org.testcontainers:junit-jupiter:1.21.4")
    testImplementation("org.testcontainers:postgresql:1.21.4")
    implementation("org.json:json:20261213")
    spotbugs("com.github.spotbugs:spotbugs:4.10.5")

    implementation("org.slf4j:slf4j-api:2.0.20")
    runtimeOnly("org.slf4j:slf4j-simple:2.0.20")
    testImplementation("com.github.valfirst:slf4j-test:3.0.3")
    implementation("org.postgresql:postgresql:42.7.15")

    // Only used by the tool that translates the Javadoc. Not part of libcobj.jar.
    "javadocI18nImplementation"("org.yaml:snakeyaml:2.7")
    "javadocI18nTestImplementation"("org.junit.jupiter:junit-jupiter:6.1.3")
    "javadocI18nTestRuntimeOnly"("org.junit.platform:junit-platform-launcher")
}

// Nothing builds with this configuration. The gradle-seed job of the CI resolves
// every configuration, without testJavaHome: this one makes it also download
// JUnit 5, which the test-all jobs use.
val junit5ForJava11: Configuration = configurations.create("junit5ForJava11") {
    isCanBeConsumed = false
    attributes {
        attribute(Usage.USAGE_ATTRIBUTE, objects.named(Usage.JAVA_RUNTIME))
    }
}

dependencies {
    "junit5ForJava11"("$junitJupiter:$junit5Version")
    "junit5ForJava11"("org.junit.platform:junit-platform-launcher")
}

configurations {
    testRuntimeOnly {
        exclude(group = "org.slf4j", module = "slf4j-simple")
    }
}

pmd {
    // Set explicitly, so that upgrading Gradle does not change the rules.
    toolVersion = "7.30.0"
    isConsoleOutput = true
    ruleSets = listOf()
    ruleSetFiles = files("${rootDir}/config/pmdRuleSet.xml")
}


spotbugs {
    excludeFilter.set(project.file("${rootDir}/config/spotbugsFilter.xml"))
}

spotless {
  java {
    googleJavaFormat("1.17.0").aosp().reflowLongStrings().skipJavadocFormatting()
  }
}

// SBOM of libcobj.jar, attached to every GitHub release.
// libcobj.jar is a shadow jar, so the third-party libraries it bundles are not
// visible from the jar itself. The SBOM lists them instead.
tasks.cyclonedxDirectBom {
    // Only the runtime classpath ends up in the shadow jar. Build-time and
    // test-only dependencies are not part of the released artifact.
    includeConfigs.set(listOf("runtimeClasspath"))
    projectType.set(Component.Type.LIBRARY)
    componentGroup.set("org.haganecobol")
    componentName.set("libcobj")
    componentVersion.set(libcobjVersion)
    schemaVersion.set(CycloneDxVersion.VERSION_16)
    // The plugin always writes both formats, and both are published as release
    // assets. Keep them next to each other instead of in the plugin's default
    // directory.
    jsonOutput.set(layout.buildDirectory.file("reports/libcobj-sbom.json"))
    xmlOutput.set(layout.buildDirectory.file("reports/libcobj-sbom.xml"))
}

// libcobj is published to Maven Central (on every release, by the
// publish-maven-central job of create-release.yml) and to GitHub Packages.
//
// The published jar is the plain jar, not the shadow jar: Maven and Gradle
// resolve the libraries libcobj depends on from the dependencies in the POM.
// The shadow jar (libcobj.jar), which bundles them, is attached to the GitHub
// releases and installed by `make install`.
//
// The credentials and the signing key are given as Gradle properties, usually
// through environment variables:
//   ORG_GRADLE_PROJECT_mavenCentralUsername / ORG_GRADLE_PROJECT_mavenCentralPassword
//     The user token of the Central Portal (https://central.sonatype.com/).
//   ORG_GRADLE_PROJECT_signingInMemoryKey / ORG_GRADLE_PROJECT_signingInMemoryKeyPassword
//     The ASCII-armored GPG private key and its passphrase.
mavenPublishing {
    configure(JavaLibrary(javadocJar = JavadocJar.Javadoc(), sourcesJar = SourcesJar.Sources()))
    publishToMavenCentral()
    // Maven Central requires signatures. Without a key (for example
    // publishToMavenLocal on a developer's machine), publish unsigned.
    if (project.hasProperty("signingInMemoryKey")) {
        signAllPublications()
    }

    coordinates("org.haganecobol", "libcobj", libcobjVersion)

    pom {
        name.set("libcobj")
        description.set(
            "The runtime library of Hagane COBOL, a compiler that translates COBOL programs" +
                " into Java programs. Java programs generated by Hagane COBOL depend on it.")
        inceptionYear.set("2021")
        url.set("https://haganecobol.org/")
        licenses {
            license {
                name.set("GNU Lesser General Public License v3.0 or later")
                url.set("https://www.gnu.org/licenses/lgpl-3.0.html")
                distribution.set("repo")
            }
        }
        developers {
            developer {
                id.set("yutaro-sakamoto")
                name.set("Yutaro Sakamoto")
                url.set("https://github.com/yutaro-sakamoto")
            }
        }
        scm {
            url.set("https://github.com/yutaro-sakamoto/Hagane-COBOL")
            connection.set("scm:git:https://github.com/yutaro-sakamoto/Hagane-COBOL.git")
            developerConnection.set("scm:git:ssh://git@github.com/yutaro-sakamoto/Hagane-COBOL.git")
        }
        issueManagement {
            system.set("GitHub")
            url.set("https://github.com/yutaro-sakamoto/Hagane-COBOL/issues")
        }
    }
}

publishing {
    repositories {
        maven {
            name = "GitHubPackages"
            // Publish to the repository the workflow runs in, so publishing
            // works on forks with the automatic GITHUB_TOKEN as well.
            url =
                uri(
                    "https://maven.pkg.github.com/" +
                        (System.getenv("GITHUB_REPOSITORY") ?: "yutaro-sakamoto/Hagane-COBOL"))
            credentials {
                username = project.findProperty("gpr.user") as String? ?: System.getenv("GITHUB_ACTOR")
                password = project.findProperty("gpr.key") as String? ?: System.getenv("GITHUB_TOKEN")
            }
        }
    }
}

application {
    mainClass.set("")
}

tasks.withType<Jar>().configureEach {
    archiveBaseName.set("libcobj")
}

// The plain jar and the shadow jar would otherwise both be written to
// build/libs/libcobj.jar. Keep build/libs/libcobj.jar for the shadow jar, which
// `make install`, the release and the CI use, and move the plain jar (only
// published to Maven repositories) out of the way.
tasks.jar {
    destinationDirectory.set(layout.buildDirectory.dir("libs/plain"))
}

// The shadow plugin adds the shadow jar to the "java" component as an optional
// variant. It has the same classifier as the plain jar, so the publication would
// contain two jars that Maven cannot tell apart. Publish only the plain jar.
(components["java"] as AdhocComponentWithVariants).withVariantsFromConfiguration(
    configurations["shadowRuntimeElements"]) {
        skip()
    }

tasks.withType<ShadowJar> {
    archiveClassifier.set("")
    // sqlite-jdbc and postgresql both have META-INF/services/java.sql.Driver.
    // mergeServiceFiles merges only the files that it gets, and by default it
    // gets the first one alone (EXCLUDE), which would lose a driver: pass it
    // all the service files, and keep the first of any other duplicates.
    duplicatesStrategy = DuplicatesStrategy.INCLUDE
    filesNotMatching("META-INF/services/**") {
        duplicatesStrategy = DuplicatesStrategy.EXCLUDE
    }
    mergeServiceFiles()
}

tasks.test {
	useJUnitPlatform()
	testLogging {
		events("passed", "skipped", "failed")
	}
}

tasks.named<Test>("test") {
    // Use JUnit Platform for unit tests.
    useJUnitPlatform()
    if (testJavaHome.isPresent) {
        executable = rootProject.file(testJavaHome.get()).resolve("bin/java").absolutePath
    }
    finalizedBy(tasks.jacocoTestReport)
}

tasks.jacocoTestReport {
    dependsOn(tasks.test)
    reports {
        xml.required.set(true)
        html.required.set(true)
    }
}

tasks.jacocoTestCoverageVerification {
    dependsOn(tasks.jacocoTestReport)
    // The CI runs this task in the job unit-test, which the required check
    // pr-checks needs: a pull request below these limits cannot be merged.
    violationRules {
        // All of libcobj, by the unit tests alone: 80% of the lines (C0) and
        // 70% of the branches (C1), which are common targets for Java
        // projects. Add unit tests for new code instead of lowering them.
        rule {
            limit {
                counter = "LINE"
                value = "COVEREDRATIO"
                minimum = "0.80".toBigDecimal()
            }
            limit {
                counter = "BRANCH"
                value = "COVEREDRATIO"
                minimum = "0.70".toBigDecimal()
            }
        }
        rule {
            element = "PACKAGE"
            includes = listOf("org.haganecobol.libcobj.sql")
            limit {
                counter = "BRANCH"
                value = "COVEREDRATIO"
                minimum = "0.80".toBigDecimal()
            }
        }
    }
}

tasks.named("check") {
    dependsOn(tasks.jacocoTestCoverageVerification)
}

// Mutation testing with PIT (https://pitest.org/): PIT changes the bytecode of
// libcobj a little at a time (a mutant), and runs the unit tests that cover the
// change. A mutant that no test notices (it survives) shows a behavior that the
// tests do not check. It takes hours for all of libcobj, so it is not part of
// `check`: the workflow mutation-test.yml runs it once a day.
//
//   ./gradlew mutationTest -PmutationClasses='org.haganecobol.libcobj.data.CobolDecimal*'
//
// PIT is started from its command line instead of a Gradle plugin, so that an
// upgrade of Gradle does not have to wait for the plugin.
val pitest: Configuration = configurations.create("pitest") {
    isCanBeConsumed = false
    attributes {
        attribute(Usage.USAGE_ATTRIBUTE, objects.named(Usage.JAVA_RUNTIME))
    }
}

dependencies {
    "pitest"("org.pitest:pitest-command-line:1.31.1")
    "pitest"("org.pitest:pitest-junit5-plugin:1.2.3")
}

tasks.register<JavaExec>("mutationTest") {
    description =
        "Runs the mutation tests of libcobj with PIT. Options:" +
            " -PmutationClasses=<comma-separated globs of classes>," +
            " -PmutationThreads=<number of mutants tested at a time>."
    group = "verification"
    val classes = providers.gradleProperty("mutationClasses").orElse("org.haganecobol.libcobj.*")
    val threads =
        providers.gradleProperty("mutationThreads")
            .orElse(Runtime.getRuntime().availableProcessors().toString())
    val reportDir = layout.buildDirectory.dir("reports/mutation")
    val testClasspath = sourceSets.test.get().runtimeClasspath

    // PIT and the classes it tests are on the same classpath.
    classpath = pitest + testClasspath
    mainClass.set("org.pitest.mutationtest.commandline.MutationCoverageReport")
    // A run that fails must not leave the report of an earlier one.
    doFirst { delete(reportDir) }
    argumentProviders.add(CommandLineArgumentProvider {
        listOf(
            "--reportDir", reportDir.get().asFile.absolutePath,
            "--targetClasses", classes.get(),
            "--targetTests", "org.haganecobol.libcobj.*",
            "--sourceDirs", mainJavaDir.absolutePath,
            "--mutableCodePaths", sourceSets.main.get().output.classesDirs.asPath,
            "--threads", threads.get(),
            // By default, all the mutants of a class are tested one after the
            // other in one JVM, which leaves the other CPUs idle in the end.
            "--mutationUnitSize", "50",
            "--outputFormats", "XML,HTML",
            "--timestampedReports", "false",
            "--verbosity", "NO_SPINNER")
    })
}

