#!/usr/bin/env python3
"""Tool of the workflow mutation-test.yml (mutation tests of libcobj).

  mutation.py shard K/N
      Prints the classes of the K-th of N parts of libcobj, for
      ./gradlew mutationTest -PmutationClasses=...
  mutation.py summary --expect N DIR
      Prints the result of the N reports (mutations.xml of PIT) under DIR in
      Markdown.
  mutation.py sync --expect N [--dry-run] DIR
      Makes the issues of the repository match the reports. Needs the
      environment variables GITHUB_TOKEN, GITHUB_REPOSITORY and GITHUB_SHA.
      Does nothing if a scheduled run newer than GITHUB_RUN_ID succeeded.
      With --dry-run, only prints what it would do.

See README.md in this directory for how the issues are organized. Only the
standard library of Python is used.
"""

import argparse
import collections
import hashlib
import json
import os
import pathlib
import re
import sys
import time
import urllib.error
import urllib.request
import xml.etree.ElementTree as ET

REPO_ROOT = pathlib.Path(__file__).resolve().parents[2]
SOURCE_DIR = "libcobj/app/src/main/java"
BASE_PACKAGE = "org.haganecobol.libcobj"

WORKFLOW = "mutation-test.yml"
LABEL = "mutation-testing"
LABEL_COLOR = "5319e7"
LABEL_DESCRIPTION = "Found by the daily mutation tests of libcobj"

# Issues of classes created in one run. The epics show the numbers of every
# class from the first run on; the issues follow, the worst classes first.
MAX_NEW_CLASS_ISSUES = 10

# GitHub accepts 65536 characters in the body of an issue.
MAX_LIST_LENGTH = 50000

UNDETECTED = {"SURVIVED", "NO_COVERAGE"}
DETECTED = {"KILLED", "TIMED_OUT", "NON_VIABLE", "MEMORY_ERROR", "RUN_ERROR"}
# PIT counts them as detected, but the JVM broke down instead of a test failing
UNCERTAIN = {"MEMORY_ERROR", "RUN_ERROR"}


class ReportError(Exception):
    """The reports are missing or incomplete, so they say nothing about the code."""


# --- Shards ---------------------------------------------------------------


def source_classes(root=REPO_ROOT):
    """Returns (name, number of lines) of every top-level class of libcobj."""
    classes = []
    base = root / SOURCE_DIR
    for path in sorted(base.rglob("*.java")):
        text = path.read_text(encoding="utf-8")
        package = ".".join(path.relative_to(base).parent.parts)
        names = re.findall(r"^(?:[a-z]+ )*(?:class|interface|enum) (\w+)", text, re.M)
        for name in names:
            classes.append((f"{package}.{name}", text.count("\n") // len(names)))
    return classes


def shard_classes(classes, k, n):
    """Returns the names of the K-th of N parts with about the same number of lines."""
    parts = [[0, []] for _ in range(n)]
    for name, lines in sorted(classes, key=lambda c: (-c[1], c[0])):
        part = min(parts, key=lambda p: p[0])
        part[0] += lines
        part[1].append(name)
    return sorted(parts[k - 1][1])


# --- Reports --------------------------------------------------------------

Mutant = collections.namedtuple("Mutant", "line method description covered")


class ClassResult:
    """The mutants of one source file."""

    def __init__(self, package, name):
        self.package = package
        self.name = name
        self.total = 0
        self.undetected = []
        self.uncertain = False

    @property
    def key(self):
        return f"class:{self.package}.{self.name}"

    @property
    def path(self):
        return f"{SOURCE_DIR}/{self.package.replace('.', '/')}/{self.name}.java"


def read_reports(directory, expected):
    """Reads the mutations.xml files under the directory into {key: ClassResult}."""
    files = sorted(pathlib.Path(directory).rglob("mutations.xml"))
    if len(files) != expected:
        raise ReportError(f"{expected} reports expected, {len(files)} found")
    classes = {}
    for file in files:
        try:
            mutations = ET.parse(file).getroot().findall("mutation")
        except ET.ParseError as e:
            raise ReportError(f"{file}: {e}") from e
        if not mutations:
            raise ReportError(f"{file}: no mutants")
        for m in mutations:
            add_mutant(classes, m, file)
    for c in classes.values():
        c.undetected.sort()
    return classes


def add_mutant(classes, m, file):
    status = m.get("status")
    if status not in UNDETECTED | DETECTED:
        raise ReportError(f"{file}: a mutant was not tested ({status})")
    package = m.findtext("mutatedClass").rpartition(".")[0]
    name = m.findtext("sourceFile").removesuffix(".java")
    result = ClassResult(package, name)
    result = classes.setdefault(result.key, result)
    result.total += 1
    if status in UNCERTAIN:
        result.uncertain = True
    if status in UNDETECTED:
        inner = m.findtext("mutatedClass").rpartition(".")[2].partition("$")[2]
        method = m.findtext("mutatedMethod")
        description = m.findtext("description").replace("org/haganecobol/libcobj/", "")
        result.undetected.append(
            Mutant(
                int(m.findtext("lineNumber")),
                f"{inner}.{method}" if inner else method,
                description,
                status == "SURVIVED",
            )
        )


def short_package(package):
    return package.removeprefix(BASE_PACKAGE).lstrip(".") or "libcobj"


def by_package(classes):
    packages = collections.defaultdict(list)
    for c in classes.values():
        packages[c.package].append(c)
    return dict(sorted(packages.items()))


def worst_first(classes):
    return sorted(classes, key=lambda c: (-len(c.undetected), c.key))


# --- Markdown -------------------------------------------------------------


def table(heading, rows):
    """rows: (name, list of ClassResult)"""
    lines = [
        f"| {heading} | Mutants | Detected | Survived | Not covered |",
        "|---|---:|---:|---:|---:|",
    ]
    for name, results in rows:
        total = sum(c.total for c in results)
        undetected = [m for c in results for m in c.undetected]
        survived = sum(m.covered for m in undetected)
        rate = 100 * (total - len(undetected)) / total
        lines.append(
            f"| {name} | {total} | {rate:.0f}% | {survived} | {len(undetected) - survived} |"
        )
    return "\n".join(lines)


def class_rows(results):
    return [(f"`{c.name}`", [c]) for c in worst_first(results) if c.undetected]


def package_rows(packages):
    return [(f"`{short_package(p)}`", results) for p, results in packages.items()]


def summary(classes):
    packages = by_package(classes)
    parts = [
        "### Mutation tests of libcobj",
        table("Package", package_rows(packages) + [("**Total**", list(classes.values()))]),
    ]
    for package, results in packages.items():
        rows = class_rows(results)
        if rows:
            parts.append(
                f"<details><summary>{short_package(package)}</summary>\n\n"
                + table("Class", rows)
                + "\n\n</details>"
            )
    return "\n\n".join(parts)


def mutant_list(result, blob_url):
    """The undetected mutants grouped by method."""
    methods = collections.defaultdict(list)
    for m in result.undetected:
        methods[m.method].append(m)
    lines = []
    length = 0
    shown = 0
    for method, mutants in methods.items():
        heading = [f"\n**`{method}`**\n"]
        for m in mutants:
            url = f"{blob_url}/{result.path}#L{m.line}"
            note = "" if m.covered else " (not covered)"
            new = heading + [f"- [L{m.line}]({url}): `{m.description}`{note}"]
            length += sum(len(line) + 1 for line in new)
            if length > MAX_LIST_LENGTH:
                rest = len(result.undetected) - shown
                lines.append(f"\n... and {rest} more: see the report of the workflow run.")
                return "\n".join(lines)
            lines += new
            heading = []
            shown += 1
    return "\n".join(lines)


def class_body(result, blob_url):
    counts = table("Class", [(f"`{result.name}`", [result])])
    command = f"./gradlew mutationTest -PmutationClasses='{result.package}.{result.name}*'"
    return f"""## Summary

The daily mutation tests changed `{result.name}` in small ways (mutants), and the unit tests of libcobj did not notice the changes below: the tests do not check these behaviors.

{counts}

## How to fix

- Add or strengthen unit tests so that they fail with each change. If the original code turns out to be wrong, fix it.
- "not covered" means that no unit test runs the line. The others are run, but no test checks the result.
- Run the mutation tests of the class in `libcobj/` (needs Docker). The report is `app/build/reports/mutation/index.html`.

```bash
{command}
```

- The workflow updates the text of this issue and closes it when no undetected mutant is left, so write your notes in comments. If the rest cannot or need not be detected (a change without any effect), close the issue as "not planned": the workflow will not reopen it.

## Undetected mutants
{mutant_list(result, blob_url)}

---

## 日本語

## 概要

毎日のmutationテストで`{result.name}`を少しずつ書き換えたところ(ミュータント)、上の「Undetected mutants」の変更にlibcobjの単体テストが気付かなかった。これらの挙動はテストで確認されていない。件数は上の表のとおり。

## 直し方

- それぞれの変更で失敗するように、単体テストを追加・強化する。元のコードのほうが誤っていた場合は、コードを直す。
- 「not covered」は、その行を実行する単体テストが無いことを表す。それ以外は、実行されているが結果を確認するテストが無い。
- 上のコマンドを`libcobj/`で実行すると、このクラスのmutationテストだけを実行できる(Dockerが必要)。レポートは`app/build/reports/mutation/index.html`。
- このIssueの本文はワークフローが更新し、検出されないミュータントが無くなると閉じる。メモはコメントに書くこと。残りが検出できない、または検出する必要がない場合(挙動が変わらない変更など)は「not planned」で閉じれば、ワークフローは再び開かない。
"""


def package_body(package, results):
    return f"""## Goal

Detect the mutants of `{package}` with the unit tests of libcobj.

{table("Class", class_rows(results))}

## Notes

- The daily mutation tests update this text, so write your notes in comments.
- Each class gets a sub-issue with its mutants, at most {MAX_NEW_CLASS_ISSUES} new ones a day in all of libcobj, the classes with the most undetected mutants first.

---

## 日本語

## 目的

`{package}`のミュータントを、libcobjの単体テストで検出できるようにする。クラスごとの件数は上の表のとおり。

## 補足

- 本文は毎日のmutationテストが更新する。メモはコメントに書くこと。
- クラスごとに、ミュータントの一覧を載せたSub-issueを作る。検出されないミュータントが多いクラスから順に、libcobj全体で1日に最大{MAX_NEW_CLASS_ISSUES}件ずつ作る。
"""


def root_body(packages, repository):
    readme = f"https://github.com/{repository}/blob/main/ci/mutation/README.md"
    return f"""## Goal

Strengthen the unit tests of libcobj where the daily mutation tests show that they do not check a behavior.

{table("Package", package_rows(packages))}

## Structure

This issue has one epic per package as sub-issues, and each epic has one issue per class. All of them have the label `{LABEL}`. See [ci/mutation/README.md]({readme}) for how the workflow manages them. It updates this text, so write your notes in comments.

---

## 日本語

## 目的

毎日のmutationテストで、挙動が確認されていないと分かった箇所の単体テストを強化する。パッケージごとの件数は上の表のとおり。

## 構成

パッケージごとのEpicをSub-issueとして持ち、各EpicがクラスごとのIssueを持つ。全てにラベル`{LABEL}`が付く。ワークフローによる管理の詳細は[ci/mutation/README.md]({readme})を参照。本文はワークフローが更新するので、メモはコメントに書くこと。
"""


# --- Issues ---------------------------------------------------------------

MARKER = re.compile(r"<!-- mutation-testing key=(\S+) digest=(\S+) -->")


class GitHub:
    """The few calls of the GitHub REST API that are needed."""

    def __init__(self, repository, token, dry_run=False):
        self.base = f"{os.environ.get('GITHUB_API_URL', 'https://api.github.com')}/repos/{repository}"
        self.token = token
        self.dry_run = dry_run
        self.next_dry_run_number = 0

    def request(self, method, path, data=None):
        if self.dry_run and method != "GET":
            print(f"dry run: {method} {path} {(data or {}).get('title', '')}".rstrip())
            self.next_dry_run_number -= 1
            return {"number": self.next_dry_run_number, "id": self.next_dry_run_number}
        headers = {
            "Accept": "application/vnd.github+json",
            "X-GitHub-Api-Version": "2022-11-28",
            "User-Agent": "libcobj-mutation-tests",
        }
        if self.token:
            headers["Authorization"] = f"Bearer {self.token}"
        body = None if data is None else json.dumps(data).encode()
        for attempt in range(1, 5):
            request = urllib.request.Request(
                self.base + path, data=body, headers=headers, method=method
            )
            try:
                with urllib.request.urlopen(request, timeout=60) as response:
                    result = json.load(response)
                break
            except urllib.error.HTTPError as e:
                # A refused request (rate limit) did nothing, so it can be sent
                # again. After a 5xx, the issue may have been created all the same.
                limited = e.code == 429 or (e.code == 403 and "retry-after" in e.headers)
                if attempt == 4 or not (limited or (method == "GET" and e.code >= 500)):
                    if e.code != 404:
                        sys.stderr.write(e.read().decode(errors="replace") + "\n")
                    raise
                time.sleep(int(e.headers.get("retry-after") or 10 * attempt))
            except (urllib.error.URLError, TimeoutError):
                if attempt == 4 or method != "GET":
                    raise
                time.sleep(10 * attempt)
        if method != "GET":
            # GitHub asks for a pause of one second between writes
            time.sleep(1)
        return result

    def has_newer_result(self, run_id):
        """Whether a scheduled run that started after the run succeeded."""
        runs = self.request(
            "GET", f"/actions/workflows/{WORKFLOW}/runs?event=schedule&status=success&per_page=1"
        )["workflow_runs"]
        return bool(runs) and runs[0]["id"] > run_id

    def ensure_label(self):
        try:
            self.request("GET", f"/labels/{LABEL}")
        except urllib.error.HTTPError as e:
            if e.code != 404:
                raise
            data = {"name": LABEL, "color": LABEL_COLOR, "description": LABEL_DESCRIPTION}
            self.request("POST", "/labels", data)

    def issues(self):
        """The issues with the label, open or closed, the oldest first."""
        result = []
        page = 1
        while True:
            chunk = self.request(
                "GET",
                f"/issues?labels={LABEL}&state=all&sort=created&direction=asc"
                f"&per_page=100&page={page}",
            )
            result += [i for i in chunk if "pull_request" not in i]
            if len(chunk) < 100:
                return result
            page += 1

    def create(self, title, body, labels):
        return self.request("POST", "/issues", {"title": title, "body": body, "labels": labels})

    def update(self, number, data):
        return self.request("PATCH", f"/issues/{number}", data)

    def add_sub_issue(self, parent, issue):
        self.request("POST", f"/issues/{parent['number']}/sub_issues", {"sub_issue_id": issue["id"]})


def muted(issue):
    """Whether a person closed the issue to say that nothing is to be done."""
    return issue["state"] == "closed" and issue.get("state_reason") in ("not_planned", "duplicate")


class Synchronizer:
    def __init__(self, github, repository, sha):
        self.github = github
        self.repository = repository
        self.blob_url = f"https://github.com/{repository}/blob/{sha}"
        self.sha = sha
        self.existing = {}
        self.new_classes = 0

    def sync(self, classes):
        self.github.ensure_label()
        for issue in self.github.issues():
            match = MARKER.search(issue["body"] or "")
            if match:
                issue["digest"] = match.group(2)
                self.existing.setdefault(match.group(1), issue)

        # The classes that need work: not those a person gave up on, or their
        # epics would never be closed
        bad = {
            k: c
            for k, c in classes.items()
            if c.undetected and not (k in self.existing and muted(self.existing[k]))
        }
        if bad:
            self.report(classes, bad)
        self.close_fixed(classes, bad)

    def report(self, classes, bad):
        packages = by_package(classes)
        root = self.put(
            "root",
            "[Epic] Mutation testing of libcobj",
            root_body(packages, self.repository),
            ["epic", "component:runtime"],
        )
        if muted(root):
            print("the epic of all of libcobj is closed as not planned: nothing to do")
            return
        parents = {}
        for package in by_package(bad):
            parents[package] = self.put(
                f"package:{package}",
                f"[Epic] Mutation testing of the package {short_package(package)} of libcobj",
                package_body(package, packages[package]),
                ["epic", self.component(package)],
                root,
            )
        for result in worst_first(bad.values()):
            parent = parents[result.package]
            if result.key not in self.existing:
                if muted(parent) or self.new_classes >= MAX_NEW_CLASS_ISSUES:
                    continue
                self.new_classes += 1
            self.put(
                result.key,
                f"Mutation testing: strengthen the unit tests of {result.name}",
                class_body(result, self.blob_url),
                [self.component(result.package)],
                parent,
            )

    @staticmethod
    def component(package):
        tooling = package.startswith(f"{BASE_PACKAGE}.user_util")
        return "component:tooling" if tooling else "component:runtime"

    def put(self, key, title, body, labels, parent=None):
        """Creates, updates or reopens the issue of the key, and returns it."""
        # Not of the commit, or every issue would change every day
        digest = hashlib.sha256(body.replace(self.sha, "").encode()).hexdigest()[:16]
        body = f"<!-- mutation-testing key={key} digest={digest} -->\n{body}"
        issue = self.existing.get(key)
        if issue is None:
            issue = self.github.create(title, body, [LABEL, "area:testing"] + labels)
            issue.setdefault("state", "open")
            print(f"created #{issue['number']}: {title}")
        elif not muted(issue):
            data = {}
            if issue["digest"] != digest:
                data["body"] = body
            if issue["state"] == "closed":
                data.update(state="open", state_reason="reopened")
            if data:
                self.github.update(issue["number"], data)
                issue["state"] = "open"
                print(f"updated #{issue['number']}: {', '.join(data)}")
        # A person may have moved it to another parent: leave it there. A run
        # that failed after creating the issue left it without one.
        if parent and not issue.get("parent_issue_url") and not muted(issue):
            self.github.add_sub_issue(parent, issue)
        return issue

    def close_fixed(self, classes, bad):
        # The JVM broke down in a mutant: the class may still need work
        unsure = {
            k: c
            for k, c in classes.items()
            if c.uncertain and self.existing.get(k, {}).get("state") == "open"
        }
        pending = {**bad, **unsure}
        packages = {c.package for c in pending.values()}
        for key, issue in self.existing.items():
            if issue["state"] != "open":
                continue
            kind, _, name = key.partition(":")
            if kind == "class":
                # A class that is gone from the reports has no code to mutate
                fixed = key not in pending
            elif kind == "package":
                fixed = name not in packages
            else:
                fixed = not pending
            if fixed:
                self.github.update(
                    issue["number"], {"state": "closed", "state_reason": "completed"}
                )
                print(f"closed #{issue['number']}")


# --- Command line ---------------------------------------------------------


def main(argv=None):
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    commands = parser.add_subparsers(dest="command", required=True)
    shard = commands.add_parser("shard")
    shard.add_argument("part", metavar="K/N")
    for name in ("summary", "sync"):
        command = commands.add_parser(name)
        command.add_argument("--expect", type=int, required=True, metavar="N")
        command.add_argument("directory", metavar="DIR")
        if name == "sync":
            command.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)

    if args.command == "shard":
        k, n = map(int, args.part.split("/"))
        if not 1 <= k <= n:
            parser.error(f"invalid part: {args.part}")
        # With the nested classes
        names = shard_classes(source_classes(), k, n)
        print(",".join(f"{name},{name}$*" for name in names))
        return 0

    try:
        classes = read_reports(args.directory, args.expect)
    except ReportError as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    if args.command == "summary":
        print(summary(classes))
        return 0
    repository = os.environ["GITHUB_REPOSITORY"]
    github = GitHub(repository, os.environ.get("GITHUB_TOKEN"), args.dry_run)
    run_id = os.environ.get("GITHUB_RUN_ID")
    if run_id and github.has_newer_result(int(run_id)):
        # An old run was run again: its commit is out of date
        print("a newer scheduled run succeeded: nothing to do")
        return 0
    Synchronizer(github, repository, os.environ["GITHUB_SHA"]).sync(classes)
    return 0


if __name__ == "__main__":
    sys.exit(main())
