/*
 * Copyright (C) 2021-2022 TOKYO SYSTEM HOUSE Co., Ltd.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation; either version 3.0,
 * or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; see the file COPYING.LIB.  If
 * not, write to the Free Software Foundation, 51 Franklin Street, Fifth Floor
 * Boston, MA 02110-1301 USA
 */
package org.haganecobol.libcobj.file;

import org.haganecobol.libcobj.data.AbstractCobolField;

/** {@code LINAGE}句を指定したファイルのページ構成（ページ本体、フッティング、上下の余白の行数と{@code LINAGE-COUNTER}）を保持するクラス。 */
public class Linage {
    private AbstractCobolField linage;
    private AbstractCobolField linageCtr;
    private AbstractCobolField latfoot;
    private AbstractCobolField lattop;
    private AbstractCobolField latbot;
    private int linLines;
    private int linFoot;
    private int linTop;
    private int linBot;

    /**
     * {@code LINAGE}句に指定したページ本体の行数を保持するフィールドを取得する。
     *
     * @return ページ本体の行数を保持するフィールド
     */
    AbstractCobolField getLinage() {
        return linage;
    }

    /**
     * {@code LINAGE}句に指定したページ本体の行数を保持するフィールドを設定する。
     *
     * @param linage ページ本体の行数を保持するフィールド
     */
    public void setLinage(AbstractCobolField linage) {
        this.linage = linage;
    }

    /**
     * {@code LINAGE-COUNTER}のフィールドを取得する。
     *
     * @return {@code LINAGE-COUNTER}のフィールド
     */
    AbstractCobolField getLinageCtr() {
        return linageCtr;
    }

    /**
     * {@code LINAGE-COUNTER}のフィールドを設定する。
     *
     * @param linageCtr {@code LINAGE-COUNTER}のフィールド
     */
    public void setLinageCtr(AbstractCobolField linageCtr) {
        this.linageCtr = linageCtr;
    }

    /**
     * {@code FOOTING}指定のフッティング領域の開始行を保持するフィールドを取得する。
     *
     * @return フッティング領域の開始行を保持するフィールド。{@code FOOTING}の指定がない場合はnull
     */
    AbstractCobolField getLatfoot() {
        return latfoot;
    }

    /**
     * {@code FOOTING}指定のフッティング領域の開始行を保持するフィールドを設定する。
     *
     * @param latfoot フッティング領域の開始行を保持するフィールド。{@code FOOTING}の指定がない場合はnull
     */
    public void setLatfoot(AbstractCobolField latfoot) {
        this.latfoot = latfoot;
    }

    /**
     * {@code TOP}指定の上部余白の行数を保持するフィールドを取得する。
     *
     * @return 上部余白の行数を保持するフィールド。{@code TOP}の指定がない場合はnull
     */
    AbstractCobolField getLattop() {
        return lattop;
    }

    /**
     * {@code TOP}指定の上部余白の行数を保持するフィールドを設定する。
     *
     * @param lattop 上部余白の行数を保持するフィールド。{@code TOP}の指定がない場合はnull
     */
    public void setLattop(AbstractCobolField lattop) {
        this.lattop = lattop;
    }

    /**
     * {@code BOTTOM}指定の下部余白の行数を保持するフィールドを取得する。
     *
     * @return 下部余白の行数を保持するフィールド。{@code BOTTOM}の指定がない場合はnull
     */
    AbstractCobolField getLatbot() {
        return latbot;
    }

    /**
     * {@code BOTTOM}指定の下部余白の行数を保持するフィールドを設定する。
     *
     * @param latbot 下部余白の行数を保持するフィールド。{@code BOTTOM}の指定がない場合はnull
     */
    public void setLatbot(AbstractCobolField latbot) {
        this.latbot = latbot;
    }

    /**
     * ページ本体の行数を取得する。<br>
     * ファイルのオープン時と改ページ時に{@code LINAGE}句のフィールドから取り出した値である。
     *
     * @return ページ本体の行数
     */
    int getLinLines() {
        return linLines;
    }

    /**
     * ページ本体の行数を設定する。
     *
     * @param linLines ページ本体の行数
     */
    public void setLinLines(int linLines) {
        this.linLines = linLines;
    }

    /**
     * フッティング領域の開始行を取得する。<br>
     * ファイルのオープン時と改ページ時に{@code FOOTING}のフィールドから取り出した値である。
     *
     * @return フッティング領域の開始行。{@code FOOTING}の指定がない場合は0
     */
    int getLinFoot() {
        return linFoot;
    }

    /**
     * フッティング領域の開始行を設定する。
     *
     * @param linFoot フッティング領域の開始行。{@code FOOTING}の指定がない場合は0
     */
    public void setLinFoot(int linFoot) {
        this.linFoot = linFoot;
    }

    /**
     * 上部余白の行数を取得する。<br>
     * ファイルのオープン時と改ページ時に{@code TOP}のフィールドから取り出した値である。
     *
     * @return 上部余白の行数。{@code TOP}の指定がない場合は0
     */
    int getLinTop() {
        return linTop;
    }

    /**
     * 上部余白の行数を設定する。
     *
     * @param linTop 上部余白の行数。{@code TOP}の指定がない場合は0
     */
    public void setLinTop(int linTop) {
        this.linTop = linTop;
    }

    /**
     * 下部余白の行数を取得する。<br>
     * ファイルのオープン時と改ページ時に{@code BOTTOM}のフィールドから取り出した値である。
     *
     * @return 下部余白の行数。{@code BOTTOM}の指定がない場合は0
     */
    int getLinBot() {
        return linBot;
    }

    /**
     * 下部余白の行数を設定する。
     *
     * @param linBot 下部余白の行数。{@code BOTTOM}の指定がない場合は0
     */
    public void setLinBot(int linBot) {
        this.linBot = linBot;
    }
}
