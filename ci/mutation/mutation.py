#!/usr/bin/env python3
"""Tool of the workflow mutation-test.yml (mutation tests of libcobj).

  mutation.py shard K/N
      Prints the classes of the K-th of N parts of libcobj, for
      ./gradlew mutationTest -PmutationClasses=...
  mutation.py summary --expect N DIR
      Prints the result of the N reports (mutations.xml of PIT) under DIR in
      Markdown.
  mutation.py sync --expect N [--dry-run] DIR
      Reports the undetected mutants in one issue for the run. Needs the
      environment variables GITHUB_TOKEN, GITHUB_REPOSITORY, GITHUB_SHA and
      GITHUB_RUN_ID.
      Does nothing if a scheduled run newer than GITHUB_RUN_ID succeeded.
      With --dry-run, only prints what it would do.

See README.md in this directory for how the issues are organized. Only the
standard library of Python is used.
"""

import argparse
import collections
import datetime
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

# GitHub accepts 65536 characters in the body of an issue.
MAX_LIST_LENGTH = 55000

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


def mutant_list(classes, blob_url):
    """The undetected mutants of each class, the worst classes first.

    The classes that do not fit in the issue are listed with their numbers.
    """
    parts = []
    rest = []
    length = 0
    for c in worst_first(classes):
        if not c.undetected:
            continue
        name = f"{short_package(c.package)}.{c.name}"
        lines = [f"[{c.name}.java]({blob_url}/{c.path})\n"]
        for m in c.undetected:
            note = "" if m.covered else " (not covered)"
            lines.append(f"- L{m.line} `{m.method}`: `{m.description}`{note}")
        text = "\n".join(lines)
        if length + len(text) > MAX_LIST_LENGTH:
            rest.append(f"- `{name}`: {len(c.undetected)}")
            continue
        length += len(text)
        parts.append(
            f"<details><summary>{name} ({len(c.undetected)})</summary>\n\n{text}\n\n</details>"
        )
    if rest:
        parts.append("Too long for this issue, see the reports of the workflow run:")
        parts.append("\n".join(rest))
    return "\n\n".join(parts)


def run_body(classes, repository, sha, run_id):
    run_url = f"https://github.com/{repository}/actions/runs/{run_id}"
    blob_url = f"https://github.com/{repository}/blob/{sha}"
    readme = f"https://github.com/{repository}/blob/main/ci/mutation/README.md"
    packages = package_rows(by_package(classes))
    return f"""## Summary

The [daily mutation tests]({run_url}) changed libcobj in small ways (mutants), and its unit tests did not notice the changes below: the tests do not check these behaviors.

{table("Package", packages + [("**Total**", list(classes.values()))])}

## How to fix

- Add or strengthen unit tests so that they fail with each change. If the original code turns out to be wrong, fix it.
- "not covered" means that no unit test runs the line. The others are run, but no test checks the result.
- Some changes have no effect and cannot be detected.
- To test one class, run this in `libcobj/` (needs Docker). The report is `app/build/reports/mutation/index.html`.

```bash
./gradlew mutationTest -PmutationClasses='{BASE_PACKAGE}.data.CobolDecimal*'
```

- The next scheduled run closes this issue, and creates a new one if undetected mutants are left. See [ci/mutation/README.md]({readme}).

## Undetected mutants

{mutant_list(classes.values(), blob_url)}

---

## 日本語

## 概要

[毎日のmutationテスト]({run_url})でlibcobjを少しずつ書き換えたところ(ミュータント)、上の「Undetected mutants」の変更に単体テストが気付かなかった。これらの挙動はテストで確認されていない。件数は上の表のとおり。

## 直し方

- それぞれの変更で失敗するように、単体テストを追加・強化する。元のコードのほうが誤っていた場合は、コードを直す。
- 「not covered」は、その行を実行する単体テストが無いことを表す。それ以外は、実行されているが結果を確認するテストが無い。
- 挙動が変わらず、検出できない変更もある。
- 1つのクラスだけを調べるには、上のコマンドを`libcobj/`で実行する(Dockerが必要)。レポートは`app/build/reports/mutation/index.html`。
- 次の定期実行がこのIssueを閉じ、検出されないミュータントが残っていれば新しいIssueを作る。詳細は[ci/mutation/README.md]({readme})を参照。
"""


def epic_body(month):
    return f"""## Goal

Collects the issues of the daily mutation tests of libcobj in {month}: one sub-issue for each run that found undetected mutants. Only the newest one is open.

---

## 日本語

## 目的

{month}に行われたlibcobjの毎日のmutationテストのIssueをまとめる。検出されないミュータントが見つかった実行ごとに、Sub-issueが1つある。開いているのは最新のものだけである。
"""


# --- Issues ---------------------------------------------------------------

MARKER = re.compile(r"<!-- mutation-testing key=(\S+) -->")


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


class Synchronizer:
    """Keeps one issue for each run that found undetected mutants.

    It is a sub-issue of the epic of the month: GitHub allows 100 sub-issues.
    """

    def __init__(self, github, repository, sha, run_id, today):
        self.github = github
        self.repository = repository
        self.sha = sha
        self.run_id = run_id
        self.today = today
        self.existing = {}

    def sync(self, classes):
        self.github.ensure_label()
        for issue in self.github.issues():
            match = MARKER.search(issue["body"] or "")
            if match:
                self.existing.setdefault(match.group(1), issue)

        keep = set()
        undetected = sum(len(c.undetected) for c in classes.values())
        if undetected:
            keep = self.report(classes, undetected)
        elif any(c.uncertain for c in classes.values()):
            # The JVM broke down in a mutant, so it may still be undetected
            print("no undetected mutants, but some could not be tested")
            return
        for key, issue in self.existing.items():
            if key not in keep and issue["state"] == "open":
                # Replaced by the issue of this run, or nothing is left to do
                reason = "not_planned" if undetected and key.startswith("run:") else "completed"
                self.github.update(issue["number"], {"state": "closed", "state_reason": reason})
                print(f"closed #{issue['number']}")

    def report(self, classes, undetected):
        """Creates the issue of the run, and returns the keys of it and its epic."""
        month = f"{self.today:%Y-%m}"
        epic = self.put(
            f"month:{month}",
            f"[Epic] Mutation tests of libcobj in {month}",
            epic_body(month),
            ["epic"],
        )
        issue = self.put(
            f"run:{self.run_id}",
            f"Mutation tests of libcobj: {undetected} undetected mutants ({self.today})",
            run_body(classes, self.repository, self.sha, self.run_id),
            [],
        )
        # A run that failed halfway and is run again finds its issue without it
        if not issue.get("parent_issue_url"):
            self.github.add_sub_issue(epic, issue)
        return {f"month:{month}", f"run:{self.run_id}"}

    def put(self, key, title, body, labels):
        """Returns the issue of the key, open, and creates it if there is none."""
        issue = self.existing.get(key)
        if issue is None:
            body = f"<!-- mutation-testing key={key} -->\n{body}"
            labels = [LABEL, "area:testing", "component:runtime"] + labels
            issue = self.github.create(title, body, labels)
            print(f"created #{issue['number']}: {title}")
        elif issue["state"] == "closed":
            self.github.update(issue["number"], {"state": "open", "state_reason": "reopened"})
            print(f"reopened #{issue['number']}")
        return issue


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
    run_id = int(os.environ["GITHUB_RUN_ID"])
    if github.has_newer_result(run_id):
        # An old run was run again: its commit is out of date
        print("a newer scheduled run succeeded: nothing to do")
        return 0
    # In Japan, where the schedule of the workflow is early in the morning
    today = datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=9))).date()
    Synchronizer(github, repository, os.environ["GITHUB_SHA"], run_id, today).sync(classes)
    return 0


if __name__ == "__main__":
    sys.exit(main())
