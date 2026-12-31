---
layout: home

hero:
  name: Hagane COBOL
  text: COBOL to Java compiler
  image:
    src: /brand/icon.svg
    alt: Hagane COBOL
  tagline: Translate COBOL programs into Java programs and run them on the JVM.
  actions:
    - theme: brand
      text: Try in your browser
      link: /guide/codespaces
    - theme: alt
      text: Linux
      link: /guide/linux
    - theme: alt
      text: Windows
      link: /guide/windows
    - theme: alt
      text: Docker
      link: /guide/docker
    - theme: alt
      text: API Reference (Javadoc)
      link: /javadoc/libcobj/index.html
      target: _self

features:
  - icon: 🌐
    title: GitHub Codespaces
    details: Run Hagane COBOL in your browser with a GitHub account. There is nothing to install.
    link: /guide/codespaces
    linkText: Try in your browser
  - icon: 🐧
    title: Linux
    details: Build from the release tarball on Ubuntu or AlmaLinux and install cobj and libcobj.jar.
    link: /guide/linux
    linkText: Install on Linux
  - icon: 🪟
    title: Windows
    details: Build cobj.exe with Visual Studio and libcobj.jar with Gradle.
    link: /guide/windows
    linkText: Install on Windows
  - icon: 🐳
    title: Docker
    details: Pull a ready-to-use image from GitHub Container Registry and try it in seconds.
    link: /guide/docker
    linkText: Run with Docker
  - icon: 📖
    title: Usage
    details: Compile and run COBOL programs, and use libcobj from Maven or Gradle.
    link: /guide/usage
    linkText: Read the guide
  - icon: 📚
    title: API Reference
    details: Javadoc of libcobj.jar, the runtime library used by the generated Java programs.
    link: /javadoc/libcobj/index.html
    target: _self
    linkText: Open Javadoc
---

## Hello World

```bash
# Translate HELLO.cbl into HELLO.java and compile it to HELLO.class
cobj HELLO.cbl

# Run it
java HELLO
```

See [Usage](./guide/usage) for more.

---

<small>Hagane COBOL was developed as a fork of [opensource COBOL 4J](https://github.com/opensourcecobol/opensourcecobol4j).</small>
