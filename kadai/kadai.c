// ==================================================
// 【課題】キャラとテーマ曲を作ろう（このファイルがベース）
//
// 【これは何？】
//   キャラのドット絵アニメと、テーマ曲（MML）を同時に流す見本。
//   今はすだちくんと、短いジングルが入っている。ここを自分の作品に書き換える
//
// 【動かし方】
//   cd kadai
//   gcc kadai.c -o kadai && ./kadai
//     → 曲が流れて、キャラが自動で動く（止めるときは control＋C）
//
// 【書き換えるところ】
//   ① テーマ曲：下の theme[] の MML（mml/README.md の早見表を見る）
//   ② 色：#define の数字（dot/dot12.c で256色の見本が見られる）
//   ③ キャラ：配列 dot の中身（2枚。増やすなら dot[3][16][16] にして FRAMES も変える）
//   ④ 動きの速さ：SPEED（1コマを表示する時間。マイクロ秒）
//
// 【自分で決めること】
//   ・何を紹介するキャラにする？（場所・人・もの・自分の好きなこと…なんでもOK）
//   ・そのキャラに合う曲は、どんな感じ？（速さ・音色・明るい／暗い）
// ==================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../mml/mml_lib.h"

#define FRAMES 2
#define LOOPS 16
#define SPEED 400000

// 色を表す文字
// . 背景  K 黒  W 白  B 茶色
// C クリーム色  P ピンク  R 赤

const char dot[FRAMES][16][17] = {
    // 1枚目
    {
        "................",
        "......BWWB......",
        "...BBBWWWWBBB...",
        "..BBBWWWWWWBBB..",
        "..BBBWWWWWWBBB..",
        "..BBBWKWWKWBBB..",
        "..BBWWCKKCWWBB..",
        "..BBWWCPPCWWBB..",
        ".....KWWPWK.....",
        "......KWWK...B..",
        "......RRRR...B..",
        ".....KBWWBKBB...",
        ".....KBWWBK.....",
        ".....KBWWBK.....",
        ".....WWBBWW.....",
        "................"
    },

    // 2枚目：しっぽと舌が動く
    {
        "................",
        "......BWWB......",
        "....BBWWWWBB....",
        "...BBWWWWWWBB...",
        "..BBBWWWWWWBBB..",
        "..BBBWKWWKWBBB..",
        "..BBWWCKKCWWBB..",
        "..BBWWCPPCWWBB..",
        ".....KWWWWK.....",
        "......KWWK......",
        "......RRRR......",
        ".....KBWWBK...B.",
        ".....KBWWBKBBB..",
        ".....KBWWBK.....",
        ".....WWBBWW.....",
        "................"
    }
};

// 文字を色番号に変換
int get_color(char c)
{
    switch (c) {
        case 'K': return 233; // 黒
        case 'W': return 231; // 白
        case 'B': return 130; // 茶色
        case 'C': return 230; // クリーム色
        case 'P': return 205; // ピンク
        case 'R': return 196; // 赤
        default:  return 159; // 水色の背景
    }
}

int main(void)
{
    // 犬のオリジナルテーマ曲
    char theme[] =
        "T145 @4 Q6 V6 O5 L8"
        "G4 A4 G E4 >C4< A4 G2 G A G A G4 >C4< b2"
        "F4 G4 F D4 B4 A4 G2 G A G A G4 A4 E2";

    mml_to_wav(theme, "theme.wav");
    system("afplay theme.wav &");

    // ドット絵のアニメーション
    for (int k = 0; k < LOOPS; k++) {
        printf("\033[H\033[J\033[?7l");

        for (int y = 0; y < 16; y++) {
            for (int x = 0; x < 16; x++) {
                int color = get_color(dot[k % FRAMES][y][x]);
                printf("\033[48;5;%dm  \033[0m", color);
            }
            printf("\n");
        }

        fflush(stdout);
        usleep(SPEED);
    }

    printf("\033[?7h");
    return 0;
}
