package org.haganecobol.libcobj.trace;

import java.io.BufferedReader;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintStream;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import org.json.JSONException;
import org.json.JSONObject;

/**
 * {@link BehaviorTrace}が記録した2つのトレースを突き合わせるコマンド。<br>
 * 一方を参照実装(例えばcobjが生成したJava)、もう一方を検証対象(例えばそれを書き換えたJava)のトレースとして、 観測可能な振る舞いが一致するかを判定する。
 *
 * <p>使い方: {@code java -cp libcobj.jar org.haganecobol.libcobj.trace.BehaviorTraceDiff [オプション]
 * 参照トレース 検証対象トレース}
 *
 * <ul>
 *   <li>storage以外のイベント(enter、display、accept、file、stop、end)は、記録された順序のとおりに1件ずつ比較する。
 *   <li>storageイベントは、プログラム名とデータ項目名の組ごとに、記録された順序で比較する。
 *       片方のトレースにしか無いデータ項目は、検証対象が変数を削除・統合した場合に起こり得るため、既定では不一致とせず報告だけ行う。
 *       ただし、あるプログラムの記憶域が片方のトレースに1件も無い場合は、記録の不備とみなして不一致とする。
 * </ul>
 *
 * <p>オプション:
 *
 * <ul>
 *   <li>{@code --ignore=種類[,種類...]}: 指定した種類のイベントを比較しない(例: {@code --ignore=enter})
 *   <li>{@code --ignore-storage=プログラム名.項目名[,...]}: 指定したデータ項目の記憶域を比較しない
 *   <li>{@code --strict-storage}: 片方のトレースにしか無いデータ項目も不一致とする
 * </ul>
 *
 * <p>終了コードは、一致すれば0、不一致があれば1、引数やファイルの誤りなどで比較できなければ2。
 */
public final class BehaviorTraceDiff {

    /** 一致したときの終了コード */
    public static final int EXIT_SAME = 0;

    /** 不一致があったときの終了コード */
    public static final int EXIT_DIFFERENT = 1;

    /** 比較できなかったときの終了コード */
    public static final int EXIT_ERROR = 2;

    private static final String STORAGE = "storage";

    /** 不一致として表示する最大件数 */
    private static final int MAX_REPORTED = 20;

    private final Set<String> ignoredKinds = new HashSet<>();
    private final Set<String> ignoredStorage = new HashSet<>();
    private boolean strictStorage;
    private final PrintStream out;
    private int differences;

    private BehaviorTraceDiff(PrintStream out) {
        this.out = out;
    }

    /**
     * コマンドの入口。
     *
     * @param args コマンドライン引数
     */
    public static void main(String[] args) {
        System.exit(run(args, System.out));
    }

    /**
     * コマンドライン引数に従って2つのトレースを比較し、結果を出力する。
     *
     * @param args コマンドライン引数
     * @param out 結果の出力先
     * @return 終了コード({@link #EXIT_SAME}、{@link #EXIT_DIFFERENT}、{@link #EXIT_ERROR}のいずれか)
     */
    public static int run(String[] args, PrintStream out) {
        BehaviorTraceDiff diff = new BehaviorTraceDiff(out);
        List<String> files = new ArrayList<>();
        for (String arg : args) {
            if (arg.startsWith("--ignore=")) {
                addAll(diff.ignoredKinds, arg.substring("--ignore=".length()));
            } else if (arg.startsWith("--ignore-storage=")) {
                addAll(diff.ignoredStorage, arg.substring("--ignore-storage=".length()));
            } else if ("--strict-storage".equals(arg)) {
                diff.strictStorage = true;
            } else if (arg.startsWith("--")) {
                out.println("Unknown option: " + arg);
                return usage(out);
            } else {
                files.add(arg);
            }
        }
        if (files.size() != 2) {
            return usage(out);
        }
        List<Entry> expected;
        List<Entry> actual;
        try {
            expected = load(files.get(0));
            actual = load(files.get(1));
        } catch (IOException | JSONException e) {
            out.println("Failed to read a trace: " + e.getMessage());
            return EXIT_ERROR;
        }
        diff.compareSequence(expected, actual);
        diff.compareStorage(expected, actual);
        if (diff.differences == 0) {
            out.println("Traces match.");
            return EXIT_SAME;
        }
        out.println(diff.differences + " difference(s) found.");
        return EXIT_DIFFERENT;
    }

    private static int usage(PrintStream out) {
        out.println(
                "Usage: cobj-tracediff [--ignore=KIND,...] [--ignore-storage=PROG.NAME,...]"
                        + " [--strict-storage] EXPECTED_TRACE ACTUAL_TRACE");
        out.println();
        out.println("Options:");
        out.println(
                "  --ignore=KIND,...               Do not compare events of the given kinds"
                        + " (enter, display, accept, file, storage, stop, end)");
        out.println(
                "  --ignore-storage=PROG.NAME,...  Do not compare the storage of the given data"
                        + " items");
        out.println(
                "  --strict-storage                Report a data item recorded in only one trace"
                        + " as a difference");
        return EXIT_ERROR;
    }

    private static void addAll(Set<String> set, String commaSeparated) {
        for (String s : commaSeparated.split(",")) {
            if (!s.isEmpty()) {
                set.add(s);
            }
        }
    }

    /** トレースの1行 */
    private static final class Entry {
        final int line;
        final String text;
        final JSONObject event;

        Entry(int line, String text, JSONObject event) {
            this.line = line;
            this.text = text;
            this.event = event;
        }

        String kind() {
            return event.optString("ev");
        }
    }

    private static List<Entry> load(String path) throws IOException {
        List<Entry> entries = new ArrayList<>();
        try (BufferedReader reader =
                new BufferedReader(
                        new InputStreamReader(new FileInputStream(path), StandardCharsets.UTF_8))) {
            String line;
            int lineNo = 0;
            while ((line = reader.readLine()) != null) {
                lineNo++;
                if (line.isEmpty()) {
                    continue;
                }
                try {
                    entries.add(new Entry(lineNo, line, new JSONObject(line)));
                } catch (JSONException e) {
                    throw new JSONException(path + ":" + lineNo + ": " + e.getMessage(), e);
                }
            }
        }
        return entries;
    }

    private void report(String message) {
        differences++;
        if (differences <= MAX_REPORTED) {
            out.println(message);
        } else if (differences == MAX_REPORTED + 1) {
            out.println("(further differences are not shown)");
        }
    }

    /** storage以外のイベントを記録された順序で比較する。最初に食い違った位置で比較を打ち切る。 */
    private void compareSequence(List<Entry> expected, List<Entry> actual) {
        List<Entry> e = sequenceEvents(expected);
        List<Entry> a = sequenceEvents(actual);
        int n = Math.min(e.size(), a.size());
        for (int i = 0; i < n; i++) {
            if (!sameEvent(e.get(i).event, a.get(i).event)) {
                report(
                        "Event #"
                                + (i + 1)
                                + " differs (expected line "
                                + e.get(i).line
                                + ", actual line "
                                + a.get(i).line
                                + "):\n  expected: "
                                + e.get(i).text
                                + "\n  actual:   "
                                + a.get(i).text);
                // 以降のイベントは位置がずれている可能性が高いため比較しない
                return;
            }
        }
        if (e.size() > n) {
            report(
                    "The actual trace ends early; the next expected event (line "
                            + e.get(n).line
                            + ") is:\n  "
                            + e.get(n).text);
        } else if (a.size() > n) {
            report(
                    "The actual trace has extra events; the first one (line "
                            + a.get(n).line
                            + ") is:\n  "
                            + a.get(n).text);
        }
    }

    private List<Entry> sequenceEvents(List<Entry> entries) {
        List<Entry> result = new ArrayList<>();
        for (Entry entry : entries) {
            String kind = entry.kind();
            if (!STORAGE.equals(kind) && !ignoredKinds.contains(kind)) {
                result.add(entry);
            }
        }
        return result;
    }

    /** 2つのイベントが同じかを判定する。displayのtextは表示用の値なので比較しない。 */
    private static boolean sameEvent(JSONObject e, JSONObject a) {
        Set<String> keys = new HashSet<>(e.keySet());
        keys.addAll(a.keySet());
        keys.remove("text");
        for (String key : keys) {
            if (!e.has(key) || !a.has(key)) {
                return false;
            }
            if (!String.valueOf(e.get(key)).equals(String.valueOf(a.get(key)))) {
                return false;
            }
        }
        return true;
    }

    /** storageイベントを、プログラム名とデータ項目名の組ごとに比較する。 */
    private void compareStorage(List<Entry> expected, List<Entry> actual) {
        if (ignoredKinds.contains(STORAGE)) {
            return;
        }
        Map<String, List<Entry>> e = storageByItem(expected);
        Map<String, List<Entry>> a = storageByItem(actual);
        // 項目単位の欠落は変数の削除・統合で起こり得るが、プログラム単位で記憶域が丸ごと無いのは
        // -fbehavior-traceを付け忘れたなど記録の不備なので、既定でも不一致とする
        Set<String> eProgs = programsWithStorage(expected);
        Set<String> aProgs = programsWithStorage(actual);
        for (String prog : eProgs) {
            if (!aProgs.contains(prog)) {
                report("No storage of program " + prog + " was recorded in the actual trace");
            }
        }
        for (String prog : aProgs) {
            if (!eProgs.contains(prog)) {
                report("No storage of program " + prog + " was recorded in the expected trace");
            }
        }
        for (Map.Entry<String, List<Entry>> item : e.entrySet()) {
            String key = item.getKey();
            List<Entry> eDumps = item.getValue();
            List<Entry> aDumps = a.get(key);
            if (aDumps == null) {
                if (aProgs.contains(programOf(eDumps.get(0)))) {
                    onlyInOneTrace(key, "expected");
                }
                continue;
            }
            int n = Math.min(eDumps.size(), aDumps.size());
            for (int i = 0; i < n; i++) {
                String eData = eDumps.get(i).event.optString("data");
                String aData = aDumps.get(i).event.optString("data");
                if (!eData.equals(aData)) {
                    report(
                            "Storage of "
                                    + key
                                    + " differs at dump #"
                                    + (i + 1)
                                    + " (expected line "
                                    + eDumps.get(i).line
                                    + ", actual line "
                                    + aDumps.get(i).line
                                    + "): "
                                    + describeByteDifference(eData, aData));
                    break;
                }
            }
            if (eDumps.size() != aDumps.size()) {
                report(
                        "Storage of "
                                + key
                                + " was dumped "
                                + eDumps.size()
                                + " time(s) in the expected trace but "
                                + aDumps.size()
                                + " time(s) in the actual trace");
            }
        }
        for (Map.Entry<String, List<Entry>> item : a.entrySet()) {
            String key = item.getKey();
            if (!e.containsKey(key) && eProgs.contains(programOf(item.getValue().get(0)))) {
                onlyInOneTrace(key, "actual");
            }
        }
    }

    private void onlyInOneTrace(String key, String which) {
        String message = "Storage of " + key + " appears only in the " + which + " trace";
        if (strictStorage) {
            report(message);
        } else {
            out.println("Note: " + message + " (not compared)");
        }
    }

    private static String programOf(Entry entry) {
        return entry.event.optString("prog");
    }

    /** 記憶域が記録されたプログラムの名前を、記録された順に返す。--ignore-storageの指定には影響されない。 */
    private static Set<String> programsWithStorage(List<Entry> entries) {
        Set<String> programs = new LinkedHashSet<>();
        for (Entry entry : entries) {
            if (STORAGE.equals(entry.kind())) {
                programs.add(programOf(entry));
            }
        }
        return programs;
    }

    private Map<String, List<Entry>> storageByItem(List<Entry> entries) {
        Map<String, List<Entry>> result = new LinkedHashMap<>();
        for (Entry entry : entries) {
            if (!STORAGE.equals(entry.kind())) {
                continue;
            }
            String key = entry.event.optString("prog") + "." + entry.event.optString("name");
            if (ignoredStorage.contains(key)) {
                continue;
            }
            List<Entry> list = result.get(key);
            if (list == null) {
                list = new ArrayList<>();
                result.put(key, list);
            }
            list.add(entry);
        }
        return result;
    }

    /** 16進文字列で表した2つの記憶域が最初に食い違うバイト位置と、その前後の内容を説明する。 */
    private static String describeByteDifference(String eHex, String aHex) {
        if (eHex.length() != aHex.length()) {
            return "the size is " + eHex.length() / 2 + " bytes vs " + aHex.length() / 2 + " bytes";
        }
        int offset = 0;
        while (offset * 2 < eHex.length() && eHex.regionMatches(offset * 2, aHex, offset * 2, 2)) {
            offset++;
        }
        int from = Math.max(0, offset - 4);
        int to = Math.min(eHex.length() / 2, offset + 12);
        return "first difference at byte offset "
                + offset
                + "\n  expected: "
                + eHex.substring(from * 2, to * 2)
                + "\n  actual:   "
                + aHex.substring(from * 2, to * 2)
                + " (bytes "
                + from
                + "-"
                + (to - 1)
                + ")";
    }
}
