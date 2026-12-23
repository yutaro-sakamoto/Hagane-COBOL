#!/usr/bin/env python3
"""Converts a JaCoCo XML report to Cobertura XML.

actions/upload-code-coverage accepts only Cobertura, which JaCoCo cannot
write. GitHub uses only the line coverage. As in JaCoCo, a line is covered if
at least one of its instructions ran.

Usage: jacoco-to-cobertura.py SOURCE_DIR < jacoco.xml > cobertura.xml

SOURCE_DIR is the root of the Java sources relative to the root of the
repository. The paths in the output are relative to the root of the repository.
"""

import sys
import time
import xml.etree.ElementTree as ET


def rate(covered, valid):
    return f"{covered / valid if valid else 0:.4f}"


def set_rates(element, covered, valid):
    element.set("line-rate", rate(covered, valid))
    element.set("branch-rate", "0")
    element.set("complexity", "0")


def convert(jacoco, source_dir):
    root = ET.Element("coverage")
    sources = ET.SubElement(root, "sources")
    ET.SubElement(sources, "source").text = "."
    packages = ET.SubElement(root, "packages")
    total_covered = total_valid = 0

    for package in jacoco.iter("package"):
        name = package.get("name")
        out_package = ET.SubElement(packages, "package", name=name.replace("/", "."))
        classes = ET.SubElement(out_package, "classes")
        package_covered = package_valid = 0
        for source in package.findall("sourcefile"):
            lines = source.findall("line")
            if not lines:
                continue
            path = "/".join(p for p in (source_dir.rstrip("/"), name, source.get("name")) if p)
            out_class = ET.SubElement(
                classes, "class", name=source.get("name").rsplit(".", 1)[0], filename=path
            )
            ET.SubElement(out_class, "methods")
            out_lines = ET.SubElement(out_class, "lines")
            covered = 0
            for line in lines:
                hit = int(line.get("ci")) > 0
                covered += hit
                ET.SubElement(
                    out_lines, "line", number=line.get("nr"), hits=str(int(hit)), branch="false"
                )
            set_rates(out_class, covered, len(lines))
            package_covered += covered
            package_valid += len(lines)
        set_rates(out_package, package_covered, package_valid)
        total_covered += package_covered
        total_valid += package_valid

    set_rates(root, total_covered, total_valid)
    root.set("lines-covered", str(total_covered))
    root.set("lines-valid", str(total_valid))
    root.set("branches-covered", "0")
    root.set("branches-valid", "0")
    root.set("version", "jacoco")
    root.set("timestamp", str(int(time.time())))
    return root


def main():
    if len(sys.argv) != 2:
        sys.exit("usage: jacoco-to-cobertura.py SOURCE_DIR < jacoco.xml > cobertura.xml")
    root = convert(ET.parse(sys.stdin.buffer).getroot(), sys.argv[1])
    if root.get("lines-valid") == "0":
        sys.exit("no lines in the JaCoCo report")
    out = sys.stdout.buffer
    out.write(b'<?xml version="1.0" encoding="UTF-8"?>\n')
    out.write(b'<!DOCTYPE coverage SYSTEM "http://cobertura.sourceforge.net/xml/coverage-04.dtd">\n')
    out.write(ET.tostring(root, encoding="utf-8"))
    out.write(b"\n")


if __name__ == "__main__":
    main()
