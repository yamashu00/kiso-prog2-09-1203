// ==================================================
// 【課題】キャラとテーマ曲を作ろう（このファイルがベース）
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
#include <unistd.h>
#include <stdio.h>
#include "../mml/mml_lib.h"

#define FRAMES 2        // 絵の枚数
#define LOOPS  90       // 何コマ表示するか
#define SPEED  400000   // 1コマの表示時間（マイクロ秒。400000 = 0.4秒）

#define _ 231
#define K 235
#define B 110
#define H 153
#define D 67
#define M 131
#define T 217
#define N 229
#define R 160

unsigned char dot[2][16][16] = {
  // 1枚目：口を開ける
  {
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,H,H,H,H,H,B,B,B,B,B,K,_,_},
    {_,K,H,H,H,H,B,B,B,B,B,B,B,B,K,_},
    {_,K,H,H,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,H,H,K,K,B,B,B,B,K,K,B,B,K,_},
    {_,K,B,B,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,B,B,K,K,K,K,K,K,K,K,B,B,K,_},
    {_,K,B,K,M,M,M,M,M,M,M,M,K,B,K,_},
    {_,K,B,K,M,T,N,T,N,T,N,M,K,B,K,_},
    {_,B,B,K,R,R,N,R,N,R,N,R,K,B,B,_},
    {_,B,H,K,R,R,R,R,R,R,R,R,K,H,B,_},
    {_,B,H,B,K,R,R,R,R,R,R,K,B,H,B,_},
    {_,B,B,B,K,R,R,R,R,R,R,K,B,B,B,_},
    {_,D,B,B,B,K,R,R,R,R,K,B,B,B,D,_},
    {_,D,D,B,B,B,K,K,K,K,B,B,B,D,D,_},
    {_,D,D,D,B,B,B,B,B,B,B,B,D,D,D,_},
  },
  // 2枚目：ラーメンをすする
  {
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,H,H,H,H,H,B,B,B,B,B,K,_,_},
    {_,K,H,H,H,H,B,B,B,B,B,B,B,B,K,_},
    {_,K,H,H,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,H,H,K,K,B,B,B,B,K,K,B,B,K,_},
    {_,K,B,B,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,B,B,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,B,B,B,K,K,K,K,K,K,B,B,B,K,_},
    {_,K,B,B,B,B,B,N,B,N,B,B,B,B,K,_},
    {_,B,B,K,R,R,R,N,R,N,R,R,K,B,B,_},
    {_,B,H,K,R,R,R,R,R,R,R,R,K,H,B,_},
    {_,B,H,B,K,R,R,R,R,R,R,K,B,H,B,_},
    {_,B,B,B,K,R,R,R,R,R,R,K,B,B,B,_},
    {_,D,B,B,B,K,R,R,R,R,K,B,B,B,D,_},
    {_,D,D,B,B,B,K,K,K,K,B,B,B,D,D,_},
    {_,D,D,D,B,B,B,B,B,B,B,B,D,D,D,_},
  },
};

int main(void)
{
    
  // ① テーマ曲を作って、裏で流す（& を付けると、鳴らしながら次に進む）
  // Hungarian Dance No. 5 - Johannes Brahms (public domain)
  char mml[] =
      "T120 @2 Q7 V5 "
      // Section starting at bar 69
      "O4 D4. G8 " // 069
      "O4 B-4. G8 " // 070
      "O4 G-4. G16 A16 " // 071
      "O4 G2 " // 072
      "O4 E-4. F16 G16 " // 073
      "O4 D2 " // 074
      "O4 C16 O3 B-16 B-16 A16 A8. O4 D16 " // 075
      "O3 G2 " // 076
      "O4 D8. G16 B-16 O5 D16 G16 B-16 " // 077
      "O6 D4. O5 B-8 " // 078
      "O5 A4. B-16 O6 C16 " // 079
      "O5 B-2 " // 080
      // Section starting at bar 81
      "O6 E-16 F16 G16 E-16 D16 E-16 F16 D16 " // 081
      "O6 C16 D16 E-16 C16 O5 B-16 O6 C16 D16 O5 B-16 " // 082
      "O6 C16 O5 B-16 B-16 A16 A8. O6 D16 " // 083
      "O5 G4 O6 G8 R8 " // 084
      "O6 D4 D4 " // 085
      "O6 E-4. D8 " // 086
      "R8 O6 C4 O5 B16 O6 C16 " // 087
      "O6 D16 C16 O5 B16 O6 D16 C4 " // 088
      "O6 C4 C4 " // 089
      "O6 D4. C8 " // 090
      "R8 O5 B-4 A16 B-16 " // 091
      "O6 C16 O5 B-16 A16 O6 C16 O5 B-4 " // 092
      "O5 A4 A4 " // 093
      "O6 C8 O5 B-4 A8 " // 094
      "O5 A8 G4 G-16 G16 " // 095
      "O5 A16 G16 G-16 A16 G8 R8 " // 096
      // Section starting at bar 97
      "O6 D8 R4 R16 O5 D16 " // 097
      "O5 E8 R8 G-8 R8 " // 098
      "O5 G8 G4 G-16 G16 " // 099
      "O5 A20 G20 G-20 G20 A20 G8 R8 " // 100
      "T90 O6 E-8 R8 D8 R8 " // 101
      "T70 Q8 O5 G2 " // 102
    ;

  mml_to_wav(mml, "hungarian_dance5.wav");

  system("afplay hungarian_dance5.wav &");

  // ② キャラのアニメを表示する
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  for (int k = 0; k < LOOPS; k++) {
    printf("\e[H\e[J\e[?7l");   // 画面消去
    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        int a = dot[k % FRAMES][y][x];
        printf("\e[48;5;%dm  \e[0m", a);
      }
      printf("\n");
    }
    fflush(stdout);
    usleep(SPEED);   // 少し待ってから次のコマへ
  }
  return 0;
}
