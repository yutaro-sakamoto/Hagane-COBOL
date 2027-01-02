# Hagane COBOL: Java変換解説

## はじめに

Hagane COBOLは、COBOLプログラムをJavaプログラムに変換して実行するコンパイラである。
本文書ではHagane COBOLのCOBOLからJavaへの変換方法について、重要な箇所を解説する。

## 変数・集団項目

COBOLで定義された変数は、AbstractCobolFieldクラスのインスタンスへ変換される。
**PICTURE句に応じて、各変数はAbstractCobolFieldクラスの派生クラスへと変換される。**
例えば、`PIC 9(5)`の変数はCobolNumericFieldクラスのインスタンスへ変換され、`PIC X(3)`の変数はCobolAlphanumericFieldに変換される。

また、AbstractCobolFieldはメモリ上のデータサイズを示すint型の変数、実際のデータをバイト配列として保持するCobolDataStorageクラス、その他の情報を格納するCobolFieldAttributeクラスを持つ。

```mermaid
classDiagram
    class AbstractCobolField {
        # int size
        # CobolDataStorage data
        # CobolFieldAttribute attr
    }
```

### CobolDataStorageクラス

```mermaid
classDiagram
    class CobolDataStorage {
        - byte[] data
        - int index
    }
```

CobolDataStorageクラスはバイト配列dataと、そのバイト配列内でのデータの格納されている先頭位置を保持するindexを持つ。

```cobol
       WORKING-STORAGE  SECTION.
       01 REC.
         05 FIELD-A PIC X(10).
         05 FIELD-B PIC (5).
         05 FIELD-B PIC X(10).
```

上記の変数定義に対して、概ね下記のようなコードを生成することで、集団項目の機能を実現している。
ただし、下記は説明のためのコードであり、実際に生成されるコードとは異なることに注意すること。

```java
byte[] bytes = new byte[25];
// 集団項目RECに対応するCobolDataStorageクラスのインスタンス。
// バイト配列dataを保持し、データの開始位置は0
CobolDataStorage rec_storage = new CobolDataStorage(/* data= */ bytes, /* index= */ 0);
// 集団項目FIELD_Aに対応するCobolDataStorageクラスのインスタンス。
// バイト配列dataを保持し、データの開始位置は0
CobolDataStorage field_a_storage = rec_storage.getSubDataStorage(/* data= */ bytes, /* index= */ 0);
// 集団項目FIELD_Bに対応するCobolDataStorageクラスのインスタンス。
// バイト配列dataを保持し、データの開始位置は10
CobolDataStorage field_b_storage = rec_storage.getSubDataStorage(/* data= */ bytes, /* index= */ 10);
// 集団項目FIELD_Cに対応するCobolDataStorageクラスのインスタンス。
// バイト配列dataを保持し、データの開始位置は15
CobolDataStorage field_b_storage = rec_storage.getSubDataStorage(/* data= */ bytes, /* index= */ 15);
```

### CobolFieldAttributeクラス

CobolFieldAttributeクラスは変数に関する様々な情報を保持するクラスである。
CobolFieldAttributeクラスのメンバ変数に格納される情報は以下の通りである。
#### type
typeは文字列型、数値型、集団項目等の情報を表すメンバ変数である。
typeの保持する値に応じて、決まったAbstractCobolFieldクラスの派生クラスが使用される。

| 定数名 | 値 | AbstractCobolFieldの派生クラス | 説明 |
| --- | --- | --- | --- |
| COB_TYPE_UNKNOWN | 0x00 | なし | 未使用 |
| COB_TYPE_GROUP |  0x01 | CobolGroupField | 集団項目 |
| COB_TYPE_BOOLEAN | 0x02 | なし | 未使用 |
| COB_TYPE_NUMERIC_DISPLAY | 0x10 | CobolNumericField | 数値型(`PIC 9`, `PIC 99V9`等) |
| COB_TYPE_NUMERIC_BINARY | 0x11 | CobolNumericBinaryField | バイナリの数値型(`PIC 9 COMP`, `PIC 9 COMP-5`等) |
| COB_TYPE_NUMERIC_PACKED | 0x12 | CobolNumericPackedField | パック10進数(`PIC 9 COMP-3`)|
| COB_TYPE_NUMERIC_FLOAT | 0x13 | なし | COMP-1が指定されていることを示す。COMP-1は未実装。 |
| COB_TYPE_NUMERIC_DOUBLE | 0x14 | なし | COMP-2が指定されていることを示す。COMP-2は未実装。 |
| COB_TYPE_ALPHANUMERIC | 0x21 | CobolAlphanumericField |文字列型(`PIC X`, `PIC X(10)`等) |
| COB_TYPE_ALPHANUMERIC_ALL | 0x22 | CobolAlphanumericAllField | 文字列定数(SPACE等)に割り当てられる。 |
| COB_TYPE_ALPHANUMERIC_EDITED | 0x23 | CobolAlphanumericEditedField | 文字列編集項目 |
| COB_TYPE_NUMERIC_EDITED | 0x24 | CobolNumericEditedField | 数値編集項目 |
| COB_TYPE_NATIONAL | 0x40 | CobolNationalField |日本語型(`PIC N`, `PIC N(10)`等) |
| COB_TYPE_NATIONAL_EDITED | 0x41 | CobolNationalEditedField | 日本語編集項目 |
| COB_TYPE_NATIONAL_ALL | 0x42 | CobolNationalAllField | 日本語項目に代入する文字列定数(SPACE等)に割り当てられる。 |

#### digits
digitsは`PIC 9(5)`等の数値型の変数のときに使われる、変数の桁数を表すメンバ変数である。
例えば、`PIC 9(5)`の場合digitsには5が格納され、`PIC 9(3)V9(4)`の場合は7が格納される。

#### scale
scaleは小数点の位置を表すためのメンバ変数である。
例えば`PIC 9(5)`の場合は`0`が格納され、`PIC 9(3)V9(4)`の場合は`4`が格納され、`PIC 9(3)PP`の場合は`-2`が格納される。

#### flag
flagはその他の情報を格納するためのメンバ変数である。
下記の表に示す値をもとに、ビットごとの論理和を計算してflagに値を格納する。

例えば、`PIC S9(5) SIGN LEADING SEPARATE`の場合を考える。
この場合は、下記の表のCOB_FLAG_SIGN, COB_FLAG_SIGN_SEPARATE, COB_FLAG_SIGN_LEADINGの3つの条件に合致するため、flagには0x01 | 0x02 | 0x04 (=0x07)が格納される。

| 定数名 | 値 | 説明 |
| --- | --- | --- |
| COB_FLAG_HAVE_SIGN | 0x01 | `PIC S9`等の符号付きの数値型であることを示す。 |
| COB_FLAG_SIGN_SEPARATE | 0x02 | `PIC S9 SIGN TRAILING SEPARATE`または`PIC S9 SIGN LEADING SEPARATE`のように符号の分離が指定されていることを示す。 |
| COB_FLAG_SIGN_LEADING | 0x04 | `PIC S9(2) SIGN LEADING`のように符号が先頭側に格納されることを示す。 |
| COB_FLAG_BLANK_ZERO | 0x08 | `PIC 9 BLANK WHEN ZERO`のようにBLANK WHEN ZERO指定されたことを示す。 |
| COB_FLAG_JUSTIFIED | 0x10 | `PIC X(3) JUSTIFIED RIGHT`のようにJUSTIFIED RIGHTが指定されたことを示す。 |
| COB_FLAG_BINARY_SWAP | 0x20 | COMP,COMP-4,BINARYのいずれかが指定されていることを示す。 |
| COB_FLAG_REAL_BINARY | 0x40 | SIGNED-SHORT,SIGNED-INT,SIGNED-LONG,UNSIGNED-SHORT,UNSIGNED-INT,UNSIGNED-LONGのいずれかが指定されていることを示す。 |
| COB_FLAG_IS_POINTER | 0x80 | POINTERが指定されていることを示す。POINTERは未実装。 |

#### pic

picはPICTURE句に書かれた文字列を保持するメンバ変数であるが、コンパイラが実行時に不要と判定した場合はnullが格納される。

編集項目の場合は特別なフォーマットのデータが格納される。
例えば、PICTURE句が`PIC ++9(3),9(2)`の数値編集項目を考える。
このPICTURE句は+が2文字、9が3文字、,が1文字、9が2文字の合計8文字の文字列であるため、picには
"+<<<2を示す4バイト整数>>>9<<<3を示す4バイト整数>>>,<<<1を示す4バイト整数>>>9<<<2を示す4バイト整数>>>"
が格納される。

## PROCEDURE DIVISION

PROCEDURE DIVISIONの各命令は、その命令に対応するlibcobj.jarに定義されたメソッドの呼び出しに変換される。
以下に代表的な命令の変換例を示す。

### DISPLAY文

COBOLのDISPLAY文は、CobolTerminalクラスのdisplayメソッドの呼び出すコードに変換される。

```cobol
DISPLAY "HELLO".
```

```java
/* a.cbl:6: DISPLAY */
CobolTerminal.display (0, 1, 1, c_1);
```

このように各文の上には、元のCOBOLソースコードのファイル名・行番号と、文の種類を示すコメントが付けられる。
ブロック`{}`は、`if`や`for`の本体、ローカル変数のスコープなど、Javaで必要な箇所にだけ出力される。

### 制御文
IF文やPERFORM VARYING文は、それぞれJavaのif文やfor文に変換される。

以下はIF文の変換例。
```cobol
         IF 1 = 1 THEN
                DISPLAY "HELLO"
         ELSE
                DISPLAY "WORLD"
         END-IF.
```

```java
/* a.cbl:6: IF */
if (((long)c_1.cmpInt (1) == 0L))
  {
    /* a.cbl:7: DISPLAY */
    CobolTerminal.display (0, 1, 1, c_2);
  }
else
  {
    /* a.cbl:9: DISPLAY */
    CobolTerminal.display (0, 1, 1, c_3);
  }
```

以下はPERFORM VARYING文の変換例。

```cobol
       PERFORM VARYING C FROM 1 BY 1 UNTIL C > 5
           DISPLAY C
       END-PERFORM.
```

```java
for(;;f_C.addInt (1))
{
  if (((long)b_C.cmpNumdisp (1, 5) >  0L))
    break;
  /* a.cbl:8: DISPLAY */
  CobolTerminal.display (0, 1, 1, f_C);
}
```

### CALL文

CALL文も、libcobj.jarに定義されたメソッドの呼び出しに変換される。

```cobol
       CALL "sub".
```

```java
/* a.cbl:6: CALL */
CobolModule.getCurrentModule ().setParameters ();
CobolCallParams.set(0);
call_sub = CobolResolve.resolve(null, "sub", call_sub);
b_RETURN_CODE.set (call_sub.run ());
```

`BY CONTENT`の引数など、引数用のローカル変数が必要なCALL文は、変数のスコープを限定するためにブロック`{}`で囲まれる。
以下は`PIC 9(3)`の変数Aを渡す場合の変換例。

```cobol
       CALL "sub" USING BY CONTENT A.
```

```java
/* a.cbl:7: CALL */
{
  CobolDataStorage content_1 = new CobolDataStorage(3);
  content_1.memcpy(b_A, 3);
  CobolModule.getCurrentModule ().setParameters (f_A);
  CobolCallParams.set(1);
  call_sub = CobolResolve.resolve(null, "sub", call_sub);
  b_RETURN_CODE.set (call_sub.run (content_1));
}
```

Hagane COBOLにおいて、CALL文で指定されたモジュール名は原則として実行時に解決される。

## プログラム全体の制御構造

COBOLでは、PROCEDURE DIVISION内はSECTIONやPARAGRAPHによって、分割される。
分割された部分を指定して、PERFORM文で処理を呼び出したり、GO TO文で特定の箇所へジャンプしたりできる。
これらの機能をJavaへ変換した際に、どのように実現されるかを解説する。
以下のプログラムを例に、詳細を説明する。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      prog.
       DATA             DIVISION.
       WORKING-STORAGE  SECTION.
       PROCEDURE        DIVISION.
       MAIN SECTION.
           PERFORM A-01.
           PERFORM A-02.
           PERFORM SUB.
           GO TO LAST-PROC.
       SUB SECTION.
       A-01.
           DISPLAY "A-01 START".
           DISPLAY "A-01 END".
       A-02.
           DISPLAY "SECT-02".
       LAST-PROC SECTION.
       LAST-MESSAGE.
           DISPLAY "END".
```

Hagane COBOLは、節(SECTION)と段落(PARAGRAPH)をそれぞれ1つのメソッドに変換する。
メソッド名は`p_節__段落`(節そのものは`p_節`)であり、PROCEDURE DIVISION内で記述された順番通りに出力される。
節の中で最初の段落より前に書かれた文は、`p_節_SECTION__DEFAULT_PARAGRAPH`という名前の段落のメソッドになる(上の例のMAIN SECTIONの処理)。
また、各メソッドには出力順に1から始まるラベル番号が割り当てられ、`p_`を`l_`に置き換えた名前の定数として宣言される。
ラベル番号1は、プログラムの入口のメソッド(上の例では`p_prog`)である。

例えば、COBOLソースコード中のA-01とA-02の処理は以下のように変換される。

```java
/* A-01 */
private int p_SUB__A_01() throws CobolRuntimeException, CobolStopRunException {
  /* prog.cbl:13: DISPLAY */
  CobolTerminal.display (0, 1, 1, c_1);
  /* prog.cbl:14: DISPLAY */
  CobolTerminal.display (0, 1, 1, c_2);

  return l_SUB__A_02;
}

/* A-02 */
private int p_SUB__A_02() throws CobolRuntimeException, CobolStopRunException {
  /* prog.cbl:16: DISPLAY */
  CobolTerminal.display (0, 1, 1, c_3);

  return l_LAST_PROC;
}
```

メソッドの戻り値は、その段落・節の実行後に続けて実行すべきラベル番号である。
続けて実行すべき処理が無い場合(手続き部の末尾に到達した場合等)は`NO_NEXT_LABEL`を返す。

変換後のクラスは、libcobj.jarに含まれるインターフェース`CobolProcedure`を実装する。
`runLabel`メソッドは、ラベル番号に対応するメソッドを呼び出す。

```java
@Override
public int runLabel(int label) throws CobolRuntimeException, CobolStopRunException {
  switch (label) {
    //...
    case l_SUB: return p_SUB();
    case l_SUB__A_01: return p_SUB__A_01();
    case l_SUB__A_02: return p_SUB__A_02();
    //...
    default: throw new IllegalArgumentException("label: " + label);
  }
}
```

ラベルの数が512を超えるプログラムでは、Javaのメソッドの大きさの制限を避けるため、
`switch`文は512個ずつ`runLabel0`、`runLabel1`、…に分割され、`runLabel`はそれらを呼び出す。

`CobolProcedure`の`execEntry`メソッドは、`NO_NEXT_LABEL`が返されるまで`runLabel`を繰り返し呼び出すことで、
段落・節の連続実行(フォールスルー)を実現している。

PERFORM文は、終端の種類に応じて`CobolProcedure`の以下のメソッドの呼び出しに変換される。

| メソッド | 対応するCOBOLの文 |
| --- | --- |
| `perform(段落)` | 段落を対象とする`PERFORM` |
| `performThrough(開始, 段落)` | 段落を終端とする`PERFORM ... THRU ...` |
| `performSection(開始, 最後の段落)` | 節を対象または終端とする`PERFORM`。2番目の引数は、終端の節に属する最後の段落 |

GO TO文は、行先のラベル番号を返す`return`文に変換される。

```java
/* PERFORM A-01 */
perform(l_SUB__A_01);

/* PERFORM A-02 */
perform(l_SUB__A_02);

/* PERFORM SUB */
performSection(l_SUB, l_SUB__A_02);

/* prog.cbl:10: GO TO */
if(true) return l_LAST_PROC;
```

※ Javaコンパイラは明らかに到達不可能なコードをエラーとして扱う。上記のコードの`if(true)`はこのコンパイルエラーを回避するために生成されている。

### ALTER文

ALTER文は、GO TO文だけからなる段落について、そのGO TO文の行先を実行時に変更する。
Hagane COBOLは、ALTER文の対象となる段落ごとに、現在の行先を保持する変数`goto_節__段落`を宣言する。
例えば、S1 SECTIONの段落SW(`GO TO SW-A.`)を`ALTER SW TO PROCEED TO SW-B`で変更するプログラムは、以下のように変換される。

```java
// 変数の宣言
private int goto_S1__SW;

// 初期化処理(GO TO文に書かれた行先)
goto_S1__SW = l_S1__SW_A;

// ALTER SW TO PROCEED TO SW-B
goto_S1__SW = l_S1__SW_B;

// 段落SWのGO TO文
if(true) return goto_S1__SW;
```

ALTER文の対象とならないGO TO文の変換結果は変わらない。

変更した行先はCALL文による呼び出しをまたいで保持されるが、CANCEL文の実行後や、INITIAL指定のプログラムの呼び出しごとに初期値へ戻る。
また、節番号が50以上の節(独立セグメント)にある行先は、別のセグメントからそのセグメントへ制御が移るたびに、`initSegment50();`のようなメソッドの呼び出しで初期値へ戻る。

### 式の中で文が必要な処理

以下の処理は、Javaの式の中で複数の文を実行する必要がある。Hagane COBOLはこれらの文を名前のついた`private`メソッドに変換し、式の中ではそのメソッドを呼び出す。

| メソッド名 | 対象 |
| --- | --- |
| `compare_番号` | `IF I * 2 > 6`のような、算術式を含む条件。比較結果の正負を表す`int`型の値を返す |
| `checked_項目名_番号` | `-debug`オプションなどで、添字や部分参照を検査する参照。検査の後、参照する項目を返す |

番号は、プログラムごとに1から始まる通し番号である。
これらのメソッドは、呼び出し元の段落・節のメソッドの直後に出力される。

例えば、以下のCOBOLソースコードを`-debug`オプション付きで変換する場合を考える。

```cobol
       MAIN-PROC.
           IF I * 2 > 6
               DISPLAY E(I)
           END-IF.
```

変換後のJavaコードは以下のようになる(ソースコードの位置を記録する`CobolUtil.setLocation`の呼び出しは省略した)。

```java
/* MAIN-PROC */
private int p_MAIN_SECTION__MAIN_PROC() throws CobolRuntimeException, CobolStopRunException {
  /* prog.cbl:10: IF */
  if (((long)compare_1() >  0L))
    {
      /* prog.cbl:11: DISPLAY */
      CobolTerminal.display (0, 1, 1, checked_E__T_2());
    }

  return NO_NEXT_LABEL; /* no more control to run */
}

private int compare_1() throws CobolStopRunException {
  f_I.checkNumeric (str_0_I);
  d0.set (b_I.getNumdisp(1));
  d2.set (2);
  d0.mul (d2);
  d1.set (6);
  return d0.compareTo (d1);
}

private AbstractCobolField checked_E__T_2() throws CobolStopRunException {
  CobolCheck.checkSubscript (b_I.getNumdisp(1), 1, 3, str_1_E, 1);
  return CobolFieldFactory.makeCobolField(2, b_E__T.getSubDataStorage(2 * (b_I.getNumdisp(1) - 1)), a_2_NumericDisplay_Digits2_Scale0);
}
```

無名クラスやラムダ式は出力しないので、1つのプログラムは常に1つのクラスファイルになる。

LINKAGE SECTIONの項目やBASED項目のように、記憶領域が実行中に変わる項目の参照は、`f_B.attachDataStorage(b_B)`のように変換される。
`attachDataStorage`は、項目に現在の記憶領域を設定し、その項目自身を返す。

## 再帰呼び出し

変換後のクラスは、プログラムが実行中かどうかを変数`active`に保持し、`isActive`メソッドで返す。
実行中のプログラムが再びCALL文で呼び出されたときの動作は、RECURSIVE指定の有無で異なる。

* RECURSIVE指定のプログラムは、呼び出しごとに新しいインスタンスを生成して実行する。
  `WORKING-STORAGE SECTION`と`FILE SECTION`の項目、ファイル、ALTER文が変更する行先は、
  最初のインスタンス(変数`root`が参照する)のものを全ての呼び出しで共有する。
  `LOCAL-STORAGE SECTION`と`LINKAGE SECTION`の項目は呼び出しごとに独立する。
* RECURSIVE指定のないプログラムは、`CobolResolve.recursiveCallError`を呼び出し、エラーを出力して実行単位を終了する。
  CALL文にON EXCEPTION指定がある場合は、呼び出す前に`CobolResolve.checkRecursiveCall`が例外をスローし、ON EXCEPTIONの処理を実行する。

`LOCAL-STORAGE SECTION`の項目は、再帰呼び出しかどうかによらず、プログラムが呼び出されるたびに`VALUE`句の値(`VALUE`句がなければ既定値)で初期化される。
`RELATIVE KEY`や`LINAGE`句など、ファイルの記述が`LOCAL-STORAGE SECTION`の項目を参照する場合、共有するファイルが実行中の呼び出しの項目を使うように、再帰呼び出しの前後で`bindLocalFileItems`メソッドが設定し直す。

自分自身を名前で直接CALLするプログラムは、RECURSIVE指定がなくても警告を出力したうえでRECURSIVE指定とみなす。

## 実行単位とスレッド

変換後のJavaコードでは、`WORKING-STORAGE`等の変数は変換後のクラスのインスタンスが保持する。
またlibcobj.jarは、モジュールスタック・例外コード・CALLの解決結果・オープン中のファイル・
`EXTERNAL`項目といった実行単位(run unit)の状態をスレッドごとに保持する。
このため、1つのJVM内の複数のスレッドが、それぞれ独立した実行単位として
COBOLプログラムを同時に実行できる。

変換後の各プログラムの`run_module`メソッドは、プログラムが実行中であることを記録して`run_program`メソッドを呼び出す。
プログラムの本体である`run_program`は、先頭で`CobolUtil.ensureInitialized()`を呼び出し、
ランタイム設定が未初期化であれば初期化する。この初期化はJVM内で高々1回だけ実行される。

`STOP RUN`の変換結果は`System.exit`を呼び出さない。
`CobolStopRunException`または`CobolStopRunSignal`を捕捉した`run_program`は
`CobolStopRunException.handleAtFrame`を呼び出し、
実行単位のルートでなければ`CobolStopRunSignal`を送出して呼び出し元のCOBOLプログラムへ巻き戻す。
ルートであれば実行単位を終了(オープン中のファイルをクローズし、スレッドの状態を破棄)して返り値を返す。

```java
} catch(CobolStopRunException e) {
  return CobolStopRunException.handleAtFrame(e.getReturnCode());
} catch(CobolStopRunSignal e) {
  return CobolStopRunException.handleAtFrame(e.getReturnCode());
}
```

プロセスを終了させるのは、変換後のプログラムの`main`メソッドだけである。
`main`は`CobolStopRunException.exitMain`を呼び出し、
`STOP RUN`で終了していた場合は、`exitMain`がその返り値で`System.exit`する。
それ以外の場合(`GOBACK`、`EXIT PROGRAM`、プログラムの末尾への到達)は、`exitMain`から復帰した`main`が
`RETURN-CODE`の値で`System.exit`する。

Javaアプリケーションから変換後のプログラムを呼び出す場合の詳細は、
[マルチスレッドのJavaアプリケーションから変換後のプログラムを呼び出す](./multithreading_JP.md)を参照。

## libcobj/の解説
libcobj.jarはHagane COBOLのランタイムであり、
`libcobj/app/src/main/java/org/haganecobol/libcobj`に格納されているJavaソースコードよりビルドされる。
これらのソースコードの概要を以下に示す。

### callディレクトリ
`libcobj/app/src/main/java/org/haganecobol/libcobj/call`に格納されているソースコードについて説明する。
このディレクトリには、CALL文に関連するクラスが定義される。

| ファイル名 | 説明 |
| --- | --- |
| CobolCallDataContent.java | CALL文呼び出しの際に使用されるクラス。 |
| CobolResolve.java | 動的にJavaのクラスをロードする処理が定義されるクラス。 |
| CobolRunnable.java | CALL文で呼び出すJavaクラスが実装すべきインターフェース。 |
| CobolSystemRoutine.java | 一部の組み込み関数を実装するクラス。 |

### commonディレクトリ
`libcobj/app/src/main/java/org/haganecobol/libcobj/common`に格納されているソースコードについて説明する。
このディレクトリには、その他のクラスが定義される。

| ファイル名 | 説明 |
| --- | --- |
| CobolCallParams.java | CALL文で渡された引数の個数を実行単位ごとに保持するクラス。 |
| CobolCheck.java | 実行時チェックに関する処理を実装するクラス。 |
| CobolConstant.java | 様々な定数を定義するクラス。 |
| CobolExternal.java | EXTERNAL句実装のためのクラス。(実装は未完成) |
| CobolFrame.java | 未使用のクラス。 |
| CobolInspect.java | INSPECT文向けの機能を実装するクラス。 |
| CobolIntrinsic.java | 組み込み関数を定義するクラス。 |
| CobolModule.java | 実行時に様々な情報を保持するクラス。 |
| CobolProcedure.java | 変換後のクラスが実装する、セクションやラベル等の制御構造のためのインターフェース。 |
| CobolRunUnit.java | 実行単位(run unit)のライフサイクルを扱うクラス。実行単位の状態はスレッドごとに保持され、`CobolRunUnit.end`で破棄する。 |
| CobolString.java | STRING文やUNSTRING文に関する処理を定義するクラス。 |
| CobolUtil.java | 雑多な処理を定義するクラス。 |

### dataディレクトリ
`libcobj/app/src/main/java/org/haganecobol/libcobj/data`に格納されているソースコードについて説明する。
このディレクトリには、COBOLプログラムで使用される変数に関するクラスが定義される。

| ファイル名 | 説明 |
| --- | --- |
| AbstractCobolField.java | 各COBOL変数のためのクラスの親クラス。 |
| CobolAlphanumericAllField.java | 文字列項目の定数のためのクラス。 |
| CobolAlphanumericEditedField.java | 文字列編集項目のためのクラス。 |
| CobolAlphanumericField.java | 文字列項目のためのクラス。 |
| CobolDataStorage.java | 変数のデータをbyte型データの配列として保持するクラス。 |
| CobolDecimal.java | 数値計算をするために使用するクラス。 |
| CobolFieldAttribute.java | COBOL変数の各種情報を保持するクラス。 |
| CobolFieldFactory.java | 動的にCOBOL変数のインスタンスを生成するためのクラス。 |
| CobolGroupField.java | 集団項目のためのクラス。 |
| CobolNationalAllField.java | 日本語文字列の定数のためのクラス。 |
| CobolNationalEditedField.java | 日本語編集項目のためのクラス。 |
| CobolNationalField.java | 日本語項目のためのクラス。 |
| CobolNumericBinaryField.java | COMP-5等のためのクラス。 |
| CobolNumericDoubleField.java | Javaのdouble型変数のためのクラス。 |
| CobolNumericEditedField.java | 数値編集項目のためのクラス。 |
| CobolNumericField.java | 数値型のためのクラス。 |
| CobolNumericPackedField.java | COMP-3のためのクラス。 |

### exceptionsディレクトリ
`libcobj/app/src/main/java/org/haganecobol/libcobj/exceptions`に格納されているソースコードについて説明する。
このディレクトリには、COBOLプログラムの実行時に発生する例外を表すクラスが定義される。

| ファイル名 | 説明 |
| --- | --- |
| CobolExceptionId.java | 例外IDを定義するクラス。 |
| CobolException.java | 例外を示すクラスの親クラス。 |
| CobolExceptionTabCode.java | 例外コードを管理するクラス。 |
| CobolGoBackException.java | GO BACK実行時に使用する例外のためのクラス。 |
| CobolRuntimeException.java | 実行時エラーに関するクラス。 |
| CobolStopRunException.java | STOP RUN実行時に使用する例外のためのクラス。実行単位の終了処理もこのクラスが行う。 |
| CobolStopRunSignal.java | CALLされたプログラムのSTOP RUNを実行単位のルートまで巻き戻すための非検査例外。 |
| CobolUndefinedException.java | 未使用のクラス。 |
| RuntimeErrorHandler.java | 例外発生時のハンドラのためのインターフェース。 |
| RuntimeExitHandler.java | プログラム終了時のハンドラのためのインターフェース。 |


### fileディレクトリ
`libcobj/app/src/main/java/org/haganecobol/libcobj/file`に格納されているソースコードについて説明する。
このディレクトリには、COBOLプログラムが扱うファイルに関連するクラスが定義される。

| ファイル名 | 説明 |
| --- | --- |
| CobolFileFactory.java | ファイルに関するインスタンスを生成するクラス。 |
| CobolFile.java | ファイルに関する共通処理を実装するクラス。 |
| CobolFileKey.java | ファイルのキーに関する処理を実装するクラス。 |
| CobolFileSort.java | ソート処理を実装するクラス。 |
| CobolIndexedFile.java | INDEXEDファイルを実装するクラス。 |
| CobolItem.java | レコード等の情報を保持するクラス。|
| CobolLineSequentialFile.java | LINCE SEQUENTCIALファイルを実装するクラス。|
| CobolRelativeFile.java | RELATIVEファイルを実装するクラス。 |
| CobolSequentialFile.java | SEQUENCIALやLINCE SEQUENTCIALファイルを実装するクラス。 |
| CobolSort.java | SORTに関する情報を保持するクラス。 |
| FileIO.java | 索引ファイル以外のファイルで入出力に使用するクラス。 |
| FileStruct.java | ファイルに関する情報を保持するクラス。 |
| IndexedCursor.java | 索引ファイルの処理で使用するクラス。 |
| IndexedFile.java | 索引ファイルに関する情報を保持するクラス。 |
| IndexedStatementCache.java | 索引ファイルで発行するSQL文のPreparedStatementをキャッシュするクラス。 |
| JvmFileLockRegistry.java | 同一JVM内の複数の実行単位による順編成・行順編成・相対編成ファイルのロックを管理するクラス。 |
| KeyComponent.java | ファイルのキーに関連するクラス。 |
| Linage.java | LINAGEに関するクラス。 |
| MemoryStruct.java | ソート処理で使用するクラス。 |

### termioディレクトリ
`libcobj/app/src/main/java/org/haganecobol/libcobj/termio`に格納されているソースコードについて説明する。
このディレクトリには、DISPLAY文やACCEPT文に関連するクラスが定義される。

| ファイル名 | 説明 |
| --- | --- |
| CobolTerminal.java | DISPLAY文やACCEPT文に関する処理を定義するクラス。 |

### sqlディレクトリ
`libcobj/app/src/main/java/org/haganecobol/libcobj/sql`に格納されているソースコードについて説明する。
このディレクトリには、EXEC SQL文（埋め込みSQL）に関連するクラスが定義される。

| ファイル名 | 説明 |
| --- | --- |
| CobolEsql.java | EXEC SQL文の実行時処理を定義するクラス。SQL接続、クエリ実行、カーソル操作、トランザクション制御等の機能を提供する。 |

### トップレベルディレクトリ
`libcobj/app/src/main/java/org/haganecobol/libcobj/`の直下に格納されているソースコードについて説明する。

| ファイル名 | 説明 |
| --- | --- |
| Const.java | libcobj内部で使用する定数を定義するクラス。 |