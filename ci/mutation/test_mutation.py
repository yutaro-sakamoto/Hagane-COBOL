"""Tests of mutation.py: python3 -m unittest discover ci/mutation"""

import contextlib
import io
import pathlib
import tempfile
import unittest

import mutation

P = mutation.BASE_PACKAGE
SHA = "1" * 40


def mutant(name, status, line=1, package="data", description="negated conditional"):
    return (
        f"<mutation detected='x' status='{status}'><sourceFile>{name}.java</sourceFile>"
        f"<mutatedClass>{P}.{package}.{name}</mutatedClass><mutatedMethod>get</mutatedMethod>"
        f"<lineNumber>{line}</lineNumber><description>{description}</description></mutation>"
    )


def read(*reports, expect=None):
    with tempfile.TemporaryDirectory() as directory:
        for i, report in enumerate(reports):
            path = pathlib.Path(directory, str(i))
            path.mkdir()
            (path / "mutations.xml").write_text(report)
        return mutation.read_reports(directory, expect or len(reports))


def results(*mutants):
    return read(f"<mutations>{''.join(mutants)}</mutations>")


class FakeGitHub:
    """Keeps the issues in memory instead of on GitHub."""

    def __init__(self):
        self.all = {}
        self.writes = 0

    def ensure_label(self):
        pass

    def issues(self):
        return [dict(i) for i in self.all.values()]

    def create(self, title, body, labels):
        self.writes += 1
        number = len(self.all) + 1
        self.all[number] = {
            "number": number, "id": 1000 + number, "title": title, "body": body,
            "labels": labels, "state": "open", "state_reason": None, "parent_issue_url": None,
        }
        return dict(self.all[number])

    def update(self, number, data):
        self.writes += 1
        self.all[number].update(data)

    def add_sub_issue(self, parent, issue):
        self.writes += 1
        assert self.all[issue["number"]]["parent_issue_url"] is None
        self.all[issue["number"]]["parent_issue_url"] = parent["number"]

    def find(self, text):
        found = [i for i in self.all.values() if text in i["title"]]
        assert len(found) == 1, (text, found)
        return found[0]


class ReportTest(unittest.TestCase):
    def test_survived_and_uncovered_mutants_are_undetected(self):
        c = results(
            mutant("A", "SURVIVED", 3), mutant("A", "NO_COVERAGE", 2),
            mutant("A", "KILLED"), mutant("A", "TIMED_OUT"),
        )[f"class:{P}.data.A"]
        self.assertEqual(c.total, 4)
        self.assertEqual([(m.line, m.covered) for m in c.undetected], [(2, False), (3, True)])

    def test_incomplete_reports_are_refused(self):
        good = f"<mutations>{mutant('A', 'SURVIVED')}</mutations>"
        for reports, expect in (
            ([good], 2),
            ([good, "<mutations>"], 2),
            ([good, "<mutations/>"], 2),
            ([f"<mutations>{mutant('A', 'NOT_STARTED')}</mutations>"], 1),
        ):
            with self.subTest(reports=reports), self.assertRaises(mutation.ReportError):
                read(*reports, expect=expect)

    def test_body_fits_in_an_issue(self):
        c = results(*(mutant("A", "SURVIVED", i, description="d" * 80) for i in range(2000)))
        body = mutation.class_body(c[f"class:{P}.data.A"], "https://example.com/blob/" + SHA)
        self.assertLess(len(body), 65000)
        self.assertIn("more: see the report", body)
        self.assertIn("## 日本語", body)


class ShardTest(unittest.TestCase):
    def test_every_class_is_in_one_shard(self):
        classes = mutation.source_classes()
        self.assertGreater(len(classes), 80)
        shards = [n for k in range(1, 5) for n in mutation.shard_classes(classes, k, 4)]
        self.assertEqual(sorted(shards), sorted(name for name, _ in classes))


    def test_no_source_file_is_left_out(self):
        base = mutation.REPO_ROOT / mutation.SOURCE_DIR
        files = {
            ".".join(p.relative_to(base).with_suffix("").parts)
            for p in base.rglob("*.java")
            if p.stem not in ("package-info", "module-info")
        }
        self.assertEqual(files - {name for name, _ in mutation.source_classes()}, set())


class RerunTest(unittest.TestCase):
    def test_old_run_does_not_replace_a_newer_result(self):
        github = mutation.GitHub("o/r", None)
        for runs, newer in (([], False), ([{"id": 5}], False), ([{"id": 6}], True)):
            github.request = lambda *_, runs=runs: {"workflow_runs": runs}
            self.assertEqual(github.has_newer_result(5), newer)


class SyncTest(unittest.TestCase):
    def setUp(self):
        self.github = FakeGitHub()

    def sync(self, classes, sha=SHA):
        with contextlib.redirect_stdout(io.StringIO()):
            mutation.Synchronizer(self.github, "o/r", sha).sync(classes)

    def test_issues_are_labeled_and_nested(self):
        self.sync(results(mutant("A", "SURVIVED"), mutant("B", "KILLED")))
        root = self.github.find("testing of libcobj")
        package = self.github.find("package data")
        issue = self.github.find("unit tests of A")
        self.assertEqual(len(self.github.all), 3)
        self.assertEqual(package["parent_issue_url"], root["number"])
        self.assertEqual(issue["parent_issue_url"], package["number"])
        for i in (root, package, issue):
            self.assertIn(mutation.LABEL, i["labels"])
        self.assertIn("epic", root["labels"])
        self.assertNotIn("epic", issue["labels"])

    def test_nothing_is_written_when_nothing_changed(self):
        self.sync(results(mutant("A", "SURVIVED")))
        writes = self.github.writes
        self.sync(results(mutant("A", "SURVIVED")), sha="2" * 40)
        self.assertEqual(self.github.writes, writes)

    def test_changed_mutants_update_the_issue(self):
        self.sync(results(mutant("A", "SURVIVED", 1)))
        self.sync(results(mutant("A", "SURVIVED", 77)))
        self.assertEqual(len(self.github.all), 3)
        self.assertIn("#L77", self.github.find("unit tests of A")["body"])

    def test_fixed_classes_are_closed_and_reopened(self):
        self.sync(results(mutant("A", "SURVIVED")))
        self.sync(results(mutant("A", "KILLED")))
        self.assertEqual({i["state"] for i in self.github.all.values()}, {"closed"})
        self.sync(results(mutant("A", "SURVIVED")))
        self.assertEqual({i["state"] for i in self.github.all.values()}, {"open"})
        self.assertEqual(len(self.github.all), 3)

    def test_broken_jvm_does_not_close_the_issue(self):
        self.sync(results(mutant("A", "SURVIVED")))
        self.sync(results(mutant("A", "RUN_ERROR")))
        self.assertEqual({i["state"] for i in self.github.all.values()}, {"open"})

    def test_not_planned_is_left_alone(self):
        self.sync(results(mutant("A", "SURVIVED")))
        self.github.find("unit tests of A").update(state="closed", state_reason="not_planned")
        self.sync(results(mutant("A", "SURVIVED", 5)))
        self.assertEqual({i["state"] for i in self.github.all.values()}, {"closed"})
        self.assertNotIn("#L5", self.github.find("unit tests of A")["body"])

    def test_new_class_issues_are_limited_the_worst_first(self):
        n = mutation.MAX_NEW_CLASS_ISSUES
        classes = results(
            *(mutant(f"C{i:02}", "SURVIVED", line) for i in range(n + 3) for line in range(i + 1))
        )
        self.sync(classes)
        self.assertEqual(len(self.github.all), 2 + n)
        self.github.find(f"unit tests of C{n + 2:02}")
        self.assertNotIn("C00", " ".join(i["title"] for i in self.github.all.values()))
        self.assertIn("`C00`", self.github.find("package data")["body"])
        self.sync(classes)
        self.assertEqual(len(self.github.all), 2 + n + 3)

    def test_issue_moved_by_a_person_stays(self):
        self.sync(results(mutant("A", "SURVIVED")))
        self.github.find("unit tests of A")["parent_issue_url"] = 99
        self.sync(results(mutant("A", "SURVIVED", 2)))
        self.assertEqual(self.github.find("unit tests of A")["parent_issue_url"], 99)


if __name__ == "__main__":
    unittest.main()
