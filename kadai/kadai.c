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
// パープルアンプ
// エレキギターのアンプを紹介するキャラ。
// テーマ曲の1拍ごとに絵が切り替わり、目とスピーカーの色が変わる。

#include <unistd.h>
#include "../mml/mml_lib.h"

#define FRAMES 2        // 絵の枚数
#define LOOPS 16        // 表示するコマ数
#define SPEED 400000    // 0.4秒（T150での1拍）

#define _ 230   // 背景（クリーム）
#define K 233   // 輪郭（黒）
#define P 54    // 本体（紫）
#define V 99    // 明るい紫
#define L 141   // 光ったところ
#define W 255   // 目（白）
#define Y 220   // 音符とつまみ（黄色）
#define D 237   // スピーカー（グレー）

unsigned char dot[FRAMES][16][16] = {
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,Y,Y,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,Y,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,Y,Y,_,_,_},
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,L,L,L,L,L,L,L,L,L,L,K,_,_},
    {_,_,K,P,Y,Y,P,P,P,P,Y,W,P,K,_,_},
    {_,_,K,P,P,P,P,P,P,P,P,P,P,K,_,_},
    {_,_,K,P,P,W,W,P,P,W,W,P,P,K,_,_},
    {_,_,K,P,P,P,P,V,V,P,P,P,P,K,_,_},
    {_,_,K,P,D,D,D,D,D,D,D,D,P,K,_,_},
    {_,_,K,P,D,V,V,D,D,V,V,D,P,K,_,_},
    {_,_,K,P,D,V,D,D,D,D,V,D,P,K,_,_},
    {_,_,K,P,D,D,D,D,D,D,D,D,P,K,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,K,K,K,_,_},
    {_,_,_,K,K,_,_,_,_,_,_,K,K,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
  },
  {
    {_,_,_,_,_,_,_,_,_,_,_,Y,Y,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,Y,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,Y,Y,_,_,_,_},
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,L,L,L,L,L,L,L,L,L,L,K,_,_},
    {_,_,K,P,Y,Y,P,P,P,P,Y,W,P,K,_,_},
    {_,_,K,P,P,P,P,P,P,P,P,P,P,K,_,_},
    {_,_,K,P,P,V,V,P,P,V,V,P,P,K,_,_},
    {_,_,K,P,P,P,L,L,L,L,P,P,P,K,_,_},
    {_,_,K,P,D,D,D,D,D,D,D,D,P,K,_,_},
    {_,_,K,P,D,L,L,D,D,L,L,D,P,K,_,_},
    {_,_,K,P,D,L,D,D,D,D,L,D,P,K,_,_},
    {_,_,K,P,D,D,D,D,D,D,D,D,P,K,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,K,K,K,_,_},
    {_,_,_,K,K,_,_,_,_,_,_,K,K,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
  },
};

int main(void)
{
  // ① オリジナルのテーマ曲を流す。
  char theme[] =
    "T150 @2 Q5 V4 O3 L8 "
    "E R E G A4 G E "
    "D E G R A G E4 "
    "B- A G E G4 A4 "
    ">C <B- A G E2";

  mml_to_wav(theme, "theme.wav");
  system("afplay theme.wav &");

  // ② 2枚のドット絵を交互に表示する。
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  for (int k = 0; k < LOOPS; k++) {
    printf("\033[H\033[J");

    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        int a = dot[k % FRAMES][y][x];
        printf("\033[48;5;%dm  \033[0m", a);
      }
      printf("\n");
    }

    fflush(stdout);
    usleep(SPEED);
  }

  return 0;
}