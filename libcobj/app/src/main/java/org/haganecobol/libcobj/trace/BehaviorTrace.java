package org.haganecobol.libcobj.trace;

import java.io.BufferedOutputStream;
import java.io.BufferedReader;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.nio.charset.Charset;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Deque;
import java.util.List;
import org.haganecobol.libcobj.common.CobolEncoding;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.json.JSONException;
import org.json.JSONObject;

/**
 * COBOLプログラムの観測可能な振る舞いをトレースファイルに記録する。<br>
 * 同じ入力で2つの実装(例えばcobjが生成したJavaと、それを書き換えたJava)を実行し、
 * 記録したトレースを{@link BehaviorTraceDiff}で突き合わせることで、振る舞いが一致するかを検証する。
 *
 * <p>環境変数{@code COB_BEHAVIOR_TRACE}にファイルのパスを指定すると記録が有効になる。 トレースは1行に1イベントのJSON
 * Lines形式で、次のイベントを記録する。
 *
 * <ul>
 *   <li>{@code enter}: プログラムの開始(CALLされた側を含む)
 *   <li>{@code display}: DISPLAY文が出力したバイト列
 *   <li>{@code accept}: ACCEPT文が受け取った結果のバイト列
 *   <li>{@code file}: ファイル操作の種類、ファイル名、FILE STATUS、レコードのバイト列
 *   <li>{@code storage}: プログラム終了時の記憶域のバイト列(cobjの{@code -fbehavior-trace}で生成したプログラムのみ)
 *   <li>{@code stop}: STOP RUNによる実行単位の終了と返り値
 *   <li>{@code end}: STOP RUNを使わない実行単位の正常終了
 * </ul>
 *
 * <p>環境変数{@code COB_BEHAVIOR_REPLAY}にトレースファイルのパスを指定すると、ACCEPT文は実際の入力や現在日時を使わず、
 * そのトレースに記録された結果を先頭から順に再生する。日付や時刻のように実行ごとに変わる入力を、比較する2つの実行で揃えるために使う。
 *
 * <p>トレースは1つのファイル、再生キューは1つで、スレッドを区別しない。複数の実行単位を並行して動かすとイベントが混ざるため、 1つの実行単位を単独で動かすときに使う。
 */
public final class BehaviorTrace {

    /** トレースの出力先を指定する環境変数の名前 */
    public static final String ENV_TRACE = "COB_BEHAVIOR_TRACE";

    /** ACCEPTを再生するトレースファイルを指定する環境変数の名前 */
    public static final String ENV_REPLAY = "COB_BEHAVIOR_REPLAY";

    private static final char[] HEX = "0123456789abcdef".toCharArray();

    private static final Object LOCK = new Object();

    /** トレースの出力先。記録が無効ならnull */
    private static OutputStream out;

    /** 再生するACCEPTイベント。再生が無効ならnull */
    private static Deque<JSONObject> replayQueue;

    static {
        String tracePath = System.getenv(ENV_TRACE);
        String replayPath = System.getenv(ENV_REPLAY);
        // 記録先のファイルを開くと中身が消えるため、再生するトレースを先に読み込む
        if (replayPath != null && !replayPath.isEmpty()) {
            replayQueue = loadAcceptEvents(replayPath);
        }
        if (tracePath != null && !tracePath.isEmpty()) {
            if (isSameFile(tracePath, replayPath)) {
                System.err.println(
                        "Error: "
                                + ENV_TRACE
                                + " and "
                                + ENV_REPLAY
                                + " name the same file; the behavior trace is not recorded.");
            } else {
                try {
                    out = new BufferedOutputStream(new FileOutputStream(tracePath));
                } catch (IOException e) {
                    System.err.println(
                            "Failed to open the behavior trace file " + tracePath + ": " + e);
                }
            }
        }
    }

    private static boolean isSameFile(String tracePath, String replayPath) {
        if (replayPath == null || replayPath.isEmpty()) {
            return false;
        }
        Path trace = Paths.get(tracePath);
        Path replay = Paths.get(replayPath);
        try {
            if (Files.exists(trace) && Files.exists(replay)) {
                return Files.isSameFile(trace, replay);
            }
        } catch (IOException e) {
            System.err.println("Failed to compare the behavior trace files: " + e);
        }
        return trace.toAbsolutePath().normalize().equals(replay.toAbsolutePath().normalize());
    }

    private BehaviorTrace() {}

    /**
     * 振る舞いの記録が有効かを返す。
     *
     * @return 環境変数{@code COB_BEHAVIOR_TRACE}で記録先が指定され、そのファイルを開けた場合はtrue
     */
    public static boolean isEnabled() {
        return out != null;
    }

    /**
     * プログラムの開始を記録する。
     *
     * @param program プログラム名
     */
    public static void enter(String program) {
        if (out == null) {
            return;
        }
        write(new Event("enter").str("prog", program));
    }

    /**
     * DISPLAY文の出力を記録する。
     *
     * @param toStdout 標準出力への出力ならtrue、標準エラー出力ならfalse
     * @param bytes 出力したバイト列。末尾の改行コードは"\n"に揃えて記録する
     * @param newline 出力の末尾に改行を出力した場合はtrue
     */
    public static void display(boolean toStdout, byte[] bytes, boolean newline) {
        if (out == null) {
            return;
        }
        if (newline) {
            // OSによって異なる改行コードを"\n"に揃え、異なるOSで記録したトレースどうしを比較できるようにする
            bytes = normalizeLineSeparator(bytes);
        }
        write(
                new Event("display")
                        .str("to", toStdout ? "stdout" : "stderr")
                        .hex("data", bytes)
                        .str("text", new String(bytes, terminalCharset())));
    }

    /**
     * ACCEPT文の実行前に呼び出し、ACCEPT文自身が例外を発生させたかを判別できるようにする。<br>
     * 記録が有効な場合は、それまでの例外コード({@link CobolRuntimeException})を退避して0にする。 退避した値は{@link
     * #accept(String, AbstractCobolField, int)}で、ACCEPT文が例外を発生させなかったときに元に戻す。
     * 記録が無効な場合は何もしない。
     *
     * @return 退避した例外コード
     */
    public static int beginAccept() {
        if (out == null) {
            return 0;
        }
        int saved = CobolRuntimeException.getExceptionCode();
        CobolRuntimeException.setExceptionCode(0);
        return saved;
    }

    /**
     * ACCEPT文の結果と、ACCEPT文自身が発生させた例外コードを記録する。
     *
     * @param source 入力元(stdin、date、timeなど)
     * @param field 入力を受け取ったCOBOL変数
     * @param saved {@link #beginAccept()}が返した値
     */
    public static void accept(String source, AbstractCobolField field, int saved) {
        if (out == null) {
            return;
        }
        int raised = CobolRuntimeException.getExceptionCode();
        if (raised == 0) {
            // ACCEPT文が例外を発生させなかった場合は、実行前の例外コードを残す
            CobolRuntimeException.setExceptionCode(saved);
        }
        writeAccept(source, field, raised);
    }

    private static void writeAccept(String source, AbstractCobolField field, int raised) {
        write(
                new Event("accept")
                        .str("src", source)
                        .hex("data", fieldBytes(field))
                        .num("exc", raised));
    }

    /**
     * 記録されたACCEPTの結果を再生する。<br>
     * 再生が有効で、次に再生するイベントの入力元とデータの長さが一致した場合は、記録された結果をCOBOL変数に格納してtrueを返す。
     * 記録時にACCEPT文自身が例外を発生させていた場合は、その例外コードも設定する。
     * 一致しない場合は警告を出力して再生を止め、falseを返す(呼び出し元は通常どおり入力を受け取る)。
     *
     * @param source 入力元(stdin、date、timeなど)
     * @param field 入力を受け取るCOBOL変数
     * @return 記録された結果を格納した場合はtrue
     */
    public static boolean replayAccept(String source, AbstractCobolField field) {
        JSONObject next;
        int raised;
        synchronized (LOCK) {
            if (replayQueue == null) {
                return false;
            }
            next = replayQueue.pollFirst();
            if (next == null) {
                System.err.println(
                        "Warning: behavior replay has no more ACCEPT events; reading live input.");
                replayQueue = null;
                return false;
            }
            byte[] data;
            try {
                data = fromHex(next.optString("data", ""));
            } catch (NumberFormatException e) {
                System.err.println(
                        "Warning: behavior replay has a broken ACCEPT event; replay stopped.");
                replayQueue = null;
                return false;
            }
            if (!source.equals(next.optString("src")) || data.length != field.getSize()) {
                System.err.println(
                        "Warning: behavior replay expected ACCEPT from "
                                + next.optString("src")
                                + " ("
                                + data.length
                                + " bytes) but the program accepts from "
                                + source
                                + " ("
                                + field.getSize()
                                + " bytes); replay stopped.");
                replayQueue = null;
                return false;
            }
            field.getDataStorage().memcpy(data, data.length);
            // ACCEPT文自身が例外を発生させていた場合だけ、その例外コードを再現する。
            // それ以前の文が残した例外コードは、検証対象の実行のものをそのまま残す
            raised = next.optInt("exc", 0);
            if (raised != 0) {
                CobolRuntimeException.setExceptionCode(raised);
            }
        }
        if (out != null) {
            writeAccept(source, field, raised);
        }
        return true;
    }

    /**
     * ファイル操作の結果を記録する。
     *
     * @param op 操作の種類(open、read、writeなど)
     * @param file ファイル名(SELECT句の名前)
     * @param assign ASSIGN句で指定された外部ファイル名。指定がない場合はnull
     * @param option 操作のオプション(OPENのモード、READのオプション、STARTの条件、WRITEの改行指定、CLOSEのオプション)
     * @param status 操作後のFILE STATUS(先頭の2バイトを記録する)
     * @param record 記録するレコード。記録しない場合はnull
     */
    public static void file(
            String op,
            String file,
            AbstractCobolField assign,
            int option,
            byte[] status,
            AbstractCobolField record) {
        if (out == null) {
            return;
        }
        Event e =
                new Event("file")
                        .str("op", op)
                        .str("file", file)
                        .str("assign", assign == null ? "" : assign.fieldToString().trim())
                        .num("opt", option)
                        .str(
                                "status",
                                new String(
                                        status,
                                        0,
                                        Math.min(2, status.length),
                                        StandardCharsets.ISO_8859_1));
        if (record != null) {
            e.hex("record", fieldBytes(record));
        }
        write(e);
    }

    /**
     * プログラム終了時の記憶域を記録する。cobjの{@code -fbehavior-trace}で生成したプログラムが呼び出す。
     *
     * @param program プログラム名
     * @param name 01レベルまたは77レベルのデータ項目の名前
     * @param storage データ項目の記憶域
     * @param size 記憶域の大きさ(バイト数)
     */
    public static void storage(String program, String name, CobolDataStorage storage, int size) {
        if (out == null || storage == null) {
            return;
        }
        write(
                new Event("storage")
                        .str("prog", program)
                        .str("name", name)
                        .hex("data", storage.getByteArray(0, size)));
    }

    /**
     * STOP RUNによる実行単位の終了を記録する。
     *
     * @param returnCode STOP RUNの返り値
     */
    public static void stop(int returnCode) {
        if (out == null) {
            return;
        }
        write(new Event("stop").num("code", returnCode));
    }

    /** STOP RUNを使わずに実行単位が正常に終了したことを記録する。 */
    public static void end() {
        if (out == null) {
            return;
        }
        write(new Event("end"));
    }

    /**
     * 末尾の改行コード({@code System.lineSeparator()})を"\n"に置き換える。
     *
     * @param bytes 末尾に改行コードを含むバイト列
     * @return 末尾の改行コードを"\n"に置き換えたバイト列
     */
    static byte[] normalizeLineSeparator(byte[] bytes) {
        return normalizeLineSeparator(bytes, System.lineSeparator());
    }

    /**
     * 末尾の改行コードを"\n"に置き換える。
     *
     * @param bytes 末尾に改行コードを含むバイト列
     * @param separator 改行コード
     * @return 末尾の改行コードを"\n"に置き換えたバイト列。末尾が改行コードでなければbytesをそのまま返す
     */
    static byte[] normalizeLineSeparator(byte[] bytes, String separator) {
        byte[] sep = separator.getBytes(StandardCharsets.ISO_8859_1);
        int start = bytes.length - sep.length;
        if ("\n".equals(separator) || start < 0) {
            return bytes;
        }
        for (int i = 0; i < sep.length; i++) {
            if (bytes[start + i] != sep[i]) {
                return bytes;
            }
        }
        byte[] result = new byte[start + 1];
        System.arraycopy(bytes, 0, result, 0, start);
        result[start] = '\n';
        return result;
    }

    private static byte[] fieldBytes(AbstractCobolField field) {
        return field.getDataStorage().getByteArray(0, field.getSize());
    }

    private static Charset terminalCharset() {
        if (CobolUtil.terminalEncoding == CobolEncoding.UTF8) {
            return StandardCharsets.UTF_8;
        }
        try {
            return Charset.forName("Shift_JIS");
        } catch (IllegalArgumentException e) {
            return StandardCharsets.ISO_8859_1;
        }
    }

    private static void write(Event e) {
        byte[] line = e.toLine().getBytes(StandardCharsets.UTF_8);
        synchronized (LOCK) {
            if (out == null) {
                return;
            }
            try {
                out.write(line);
                // STOP RUNはSystem.exitで終了するため、イベントごとに書き出しておく
                out.flush();
            } catch (IOException ex) {
                System.err.println("Failed to write the behavior trace: " + ex);
                out = null;
            }
        }
    }

    private static Deque<JSONObject> loadAcceptEvents(String path) {
        Deque<JSONObject> queue = new ArrayDeque<>();
        try (BufferedReader reader =
                new BufferedReader(
                        new InputStreamReader(new FileInputStream(path), StandardCharsets.UTF_8))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.isEmpty()) {
                    continue;
                }
                JSONObject event = new JSONObject(line);
                if ("accept".equals(event.optString("ev"))) {
                    queue.addLast(event);
                }
            }
        } catch (IOException | JSONException e) {
            System.err.println("Failed to load the behavior replay file " + path + ": " + e);
            return null;
        }
        return queue;
    }

    /**
     * バイト列を16進文字列に変換する。
     *
     * @param bytes 変換するバイト列
     * @return 小文字の16進文字列
     */
    static String toHex(byte[] bytes) {
        char[] chars = new char[bytes.length * 2];
        for (int i = 0; i < bytes.length; i++) {
            chars[i * 2] = HEX[(bytes[i] >> 4) & 0xf];
            chars[i * 2 + 1] = HEX[bytes[i] & 0xf];
        }
        return new String(chars);
    }

    /**
     * 16進文字列をバイト列に変換する。
     *
     * @param hex 変換する16進文字列
     * @return 変換したバイト列
     */
    static byte[] fromHex(String hex) {
        byte[] bytes = new byte[hex.length() / 2];
        for (int i = 0; i < bytes.length; i++) {
            bytes[i] = (byte) Integer.parseInt(hex.substring(i * 2, i * 2 + 2), 16);
        }
        return bytes;
    }

    /** キーの順序を保ったまま1行のJSONを組み立てる */
    private static final class Event {
        private final List<String> members = new ArrayList<>();

        Event(String kind) {
            members.add("\"ev\":" + JSONObject.quote(kind));
        }

        Event str(String key, String value) {
            members.add(JSONObject.quote(key) + ":" + JSONObject.quote(value == null ? "" : value));
            return this;
        }

        Event hex(String key, byte[] value) {
            return str(key, toHex(value));
        }

        Event num(String key, int value) {
            members.add(JSONObject.quote(key) + ":" + value);
            return this;
        }

        String toLine() {
            return "{" + String.join(",", members) + "}\n";
        }
    }
}
