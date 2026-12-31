#!/bin/bash
#
# Replace the version number of Hagane COBOL for a release.
#
#   ./update-version.sh <old version> <new version>
#   ./update-version.sh 2.0.0 3.0.0
#
# Only the version strings and `configure` are updated. The files listed at the
# end of the output have to be edited by hand.

set -eu

old_version=${1:-}
new_version=${2:-}

for version in "$old_version" "$new_version"; do
    if ! [[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
        echo "Usage: $0 <old version> <new version> (e.g. $0 2.0.0 3.0.0)" >&2
        exit 1
    fi
done

cd "$(dirname "$0")"

if ! grep -qF "AC_INIT([Hagane COBOL],[$old_version]," configure.ac; then
    echo "Error: the current version in configure.ac is not $old_version" >&2
    exit 1
fi

# Escape the dots, so that they match only dots
old_regex=${old_version//./\\.}

tmpfile=$(mktemp)
trap 'rm -f "$tmpfile"' EXIT

function replace_in_file()
{
    local file=$1 script=$2
    sed -E "$script" "$file" > "$tmpfile"
    if cmp -s "$file" "$tmpfile"; then
        echo "Error: $old_version was not found in $file" >&2
        exit 1
    fi
    # Not mv, to keep the permissions of the file
    cat "$tmpfile" > "$file"
    echo "updated: $file"
}

# Files in which every occurrence is the current version
for file in \
    configure.ac \
    doc/cobj-api_SpringBoot.md \
    doc/cobj-api_SpringBoot_JP.md \
    doc/configuration-params-JP.md \
    libcobj/app/build.gradle.kts \
    libcobj/app/src/main/java/org/haganecobol/libcobj/Const.java \
    libcobj/app/src/main/java/org/haganecobol/libcobj/user_util/cobj_api/ApiFilesOptions.java \
    tests/command-line-options.src/info-java-dir.at \
    tests/package.m4 \
    website/guide/docker.md \
    website/ja/guide/docker.md \
    win/config.h
do
    replace_in_file "$file" "s/$old_regex/$new_version/g"
done

# Files that also describe past versions ("Changes in 2.0.0", "upgrading from
# 2.0.0"). Replace only the version in tags, archives, Docker images and
# dependencies, and in the example of the SARIF output.
for file in \
    README.md \
    README_JP.md \
    website/guide/linux.md \
    website/guide/usage.md \
    website/ja/guide/linux.md \
    website/ja/guide/usage.md
do
    replace_in_file "$file" \
        "s/(hagane-cobol-v|tags\/v|Hagane-COBOL-|hagane-cobol:|libcobj:|<version>|\"version\": \")$old_regex/\1$new_version/g"
done

# Run only autoconf: autoreconf and automake also regenerate aclocal.m4 and
# Makefile.in, which brings in unrelated differences of the environment.
autoconf
echo "updated: configure"

cat <<EOS

Edit these files by hand:
  CHANGELOG.md, NEWS, ReleaseNote.md, ChangeLog   release notes and date
  README.md, README_JP.md                         "Changes in $new_version"
  website/guide/, website/ja/guide/               notes on upgrading
  doc/requirements-all.md                         platforms of $new_version
  README.md, README_JP.md, website/guide/linux.md, website/ja/guide/linux.md,
  website/index.md, website/ja/index.md           platforms and how to install, if changed
  SECURITY.md                                     supported versions

Title the pull request "Release Hagane COBOL $new_version": the CI tests Amazon
Linux 2023 only when the title starts with "Release Hagane COBOL ".

Remaining occurrences of $old_version (check that they are about a past version):
EOS
git grep -nIF "$old_version" -- . \
    ':!CHANGELOG.md' ':!NEWS' ':!ChangeLog' ':!ReleaseNote.md' ':!website/package-lock.json' \
    ':!configure' ':!update-version.sh' || true
