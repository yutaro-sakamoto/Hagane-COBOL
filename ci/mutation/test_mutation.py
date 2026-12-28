"""Tests of mutation.py: python3 -m unittest discover ci/mutation"""

import contextlib
import datetime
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
        mutants = [
            mutant(f"C{c}", "SURVIVED", i, description="d" * 80)
            for c in range(40) for i in range(100)
        ]
        body = mutation.run_body(results(*mutants), "yutaro-sakamoto/Hagane-COBOL", SHA, 1)
        self.assertLess(len(body), 65000)
        self.assertIn("Too long for this issue", body)
        for c in range(40):
            self.assertIn(f"data.C{c}", body)
        self.assertEqual(body.count("<details>"), body.count("</details>"))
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

    def sync(self, classes, run_id=1, today=datetime.date(2027, 1, 5)):
        with contextlib.redirect_stdout(io.StringIO()):
            mutation.Synchronizer(self.github, "o/r", SHA, run_id, today).sync(classes)

    def runs(self):
        return [i for i in self.github.all.values() if "epic" not in i["labels"]]

    def states(self):
        return [(i["state"], i["state_reason"]) for i in self.runs()]

    def test_one_issue_for_a_run(self):
        self.sync(results(
            mutant("A", "SURVIVED", 3), mutant("B", "NO_COVERAGE", 4),
            mutant("C", "SURVIVED", 5, package="file"),
        ))
        (issue,) = self.runs()
        self.assertIn("3 undetected mutants (2027-01-05)", issue["title"])
        for text in ("/data/A.java)\n\n- L3 ", "/data/B.java)\n\n- L4 ", "/file/C.java)\n\n- L5 "):
            self.assertIn(text, issue["body"])
        epic = self.github.find("[Epic]")
        self.assertEqual(issue["parent_issue_url"], epic["number"])
        for i in (issue, epic):
            self.assertIn(mutation.LABEL, i["labels"])

    def test_every_run_replaces_the_issue_of_the_one_before(self):
        for run_id in (1, 2, 3):
            self.sync(results(mutant("A", "SURVIVED")), run_id)
        self.assertEqual(
            self.states(), [("closed", "not_planned"), ("closed", "not_planned"), ("open", None)]
        )
        self.assertEqual(self.github.find("[Epic]")["state"], "open")

    def test_a_run_that_is_run_again_creates_nothing(self):
        self.sync(results(mutant("A", "SURVIVED")))
        writes = self.github.writes
        self.sync(results(mutant("A", "SURVIVED")))
        self.assertEqual(self.github.writes, writes)

    def test_nothing_undetected_closes_the_issues(self):
        self.sync(results(mutant("A", "KILLED")))
        self.assertEqual(self.github.all, {})
        self.sync(results(mutant("A", "SURVIVED")))
        self.sync(results(mutant("A", "KILLED")), 2)
        self.assertEqual({i["state_reason"] for i in self.github.all.values()}, {"completed"})
        self.assertEqual(len(self.runs()), 1)

    def test_broken_jvm_does_not_close_the_issue(self):
        self.sync(results(mutant("A", "SURVIVED")))
        self.sync(results(mutant("A", "RUN_ERROR")), 2)
        self.assertEqual({i["state"] for i in self.github.all.values()}, {"open"})

    def test_each_month_has_an_epic(self):
        self.sync(results(mutant("A", "SURVIVED")))
        self.sync(results(mutant("A", "SURVIVED")), 2, datetime.date(2027, 2, 1))
        self.assertEqual(self.github.find("in 2027-01")["state"], "closed")
        self.assertEqual(self.github.find("in 2027-02")["state"], "open")


if __name__ == "__main__":
    unittest.main()
