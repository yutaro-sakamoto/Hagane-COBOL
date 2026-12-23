#!/bin/bash
# Makes the coverage reports from the results of test-all with
# TEST_ALL_COVERAGE=1, of one run or of several shards. See README.md.
#
# Usage: ci/coverage/report.sh [DATA_DIR [OUTPUT_DIR]]
#   DATA_DIR    contains the coverage/ directories of test-all, at any depth
#               (default: .test-all/coverage)
#   OUTPUT_DIR  default: .test-all/coverage-report. It gets cobj.xml and
#               libcobj.xml (Cobertura), and cobj/ and libcobj/ (HTML)
set -euo pipefail

TOP=$(cd "$(dirname "$0")/../.." && pwd)
DATA=$(readlink -f "${1:-$TOP/.test-all/coverage}")
OUT=$(readlink -m "${2:-$TOP/.test-all/coverage-report}")
SOURCE_DIR=libcobj/app/src/main/java

die() {
  echo "$*" >&2
  exit 1
}

mapfile -t traces < <(find "$DATA" -name gcovr.json | sort)
[ ${#traces[@]} -gt 0 ] || die "no gcovr.json in $DATA"
[ -n "$(find "$DATA" -name '*.exec' -size +0 | head -n 1)" ] || die "no *.exec in $DATA"

# In the CI, DATA_DIR has a directory coverage-data-...-K-N for each shard K/N
# (test-all.yml). Without one of them, the coverage would be too low.
for d in "$DATA"/coverage-data-*; do
  [ -d "$d" ] || continue
  n=${d##*-}
  prefix=${d%-*-*}
  for ((k = 1; k <= n; k++)); do
    for f in gcovr.json jacoco/tests.exec; do
      [ -s "$prefix-$k-$n/$f" ] || die "no $f of shard $k/$n in $DATA (rerun all the jobs of the run)"
    done
  done
done

rm -rf "$OUT"
mkdir -p "$OUT/cobj"
log=$(mktemp)
trap 'rm -f "$log"' EXIT

cd "$TOP"
args=()
for f in "${traces[@]}"; do
  args+=(-a "$f")
done
gcovr -r . "${args[@]}" --cobertura "$OUT/cobj.xml" --html-details "$OUT/cobj/index.html"

(cd libcobj && ./gradlew coverageReport --rerun -PcoverageExecDir="$DATA") 2>&1 | tee "$log"
# The classes compiled here must be the ones that the tests ran. If they are
# not, JaCoCo leaves out what it recorded for them and only prints a warning.
if grep -Eq 'do not? match with execution data' "$log"; then
  die "the classes of libcobj are not the ones that were tested"
fi
report=libcobj/app/build/reports/jacoco/coverageReport
cp -r "$report/html" "$OUT/libcobj"
python3 ci/coverage/jacoco-to-cobertura.py "$SOURCE_DIR" \
  < "$report/coverageReport.xml" > "$OUT/libcobj.xml"

summary=$(python3 - "$OUT/cobj.xml" "$OUT/libcobj.xml" << 'EOF'
import sys
import xml.etree.ElementTree as ET

print("| | Lines | Covered | Coverage |\n|---|---:|---:|---:|")
rows = []
for path in sys.argv[1:]:
    root = ET.parse(path).getroot()
    rows.append((path.rsplit("/", 1)[1][:-4], int(root.get("lines-valid")), int(root.get("lines-covered"))))
rows.append(("Total", sum(r[1] for r in rows), sum(r[2] for r in rows)))
for name, valid, covered in rows:
    print(f"| {name} | {valid} | {covered} | {100 * covered / valid:.2f}% |")
EOF
)
echo "$summary"
if [ -n "${GITHUB_STEP_SUMMARY:-}" ]; then
  printf '### Line coverage\n\n%s\n' "$summary" >> "$GITHUB_STEP_SUMMARY"
fi
echo "reports: $OUT"
