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
#include <unistd.h>
#include "../mml/mml_lib.h"

#define FRAMES 2        // 絵の枚数
#define LOOPS  16       // 何コマ表示するか
#define SPEED  400000   // 1コマの表示時間（マイクロ秒。400000 = 0.4秒）

#define W 255
#define B 1
#define G1 22
#define G2 71
#define G3 36
#define Y 228
#define P1 223
#define P2 216
#define P3 180
#define P4 219
#define G4 115
#define G5 72
#define _ 0

unsigned char dot[2][16][16] = {
  {
    {_,_,_,_,_,G1,G1,G1,G1,G1,G1,G1,_,_,_,_},
    {_,_,_,G1,G1,G1,G2,G1,G1,G1,G1,G1,G1,_,_,_},
    {_,_,G1,G2,W,W,W,W,W,G2,G2,W,G2,W,_,_},
    {_,_,W,W,W,W,Y,W,W,W,W,W,W,W,W,_},
    {_,W,Y,W,Y,W,W,P2,P1,W,Y,W,P2,W,Y,W},
    {_,Y,W,W,Y,W,Y,P2,P1,W,Y,W,P1,P1,W,W},
    {W,W,W,P2,W,W,W,P1,P1,W,W,W,P1,P1,P1,W},
    {W,W,W,P1,P1,P1,W,P1,P1,W,P1,P1,P1,P1,P1,W},
    {W,W,W,P1,W,G3,P1,P1,P1,P1,W,G3,P1,P1,P1,W},
    {W,W,W,P1,G3,G3,P1,P2,P2,P1,G3,G3,P1,P1,P1,_},
    {W,W,W,P2,G2,Y,P1,P2,P2,P1,G2,Y,P3,P1,_,_},
    {_,W,W,P2,P2,P1,P1,P1,P1,P1,P1,P2,P2,P1,_,_},
    {_,P4,P4,_,P1,P1,P1,P1,P1,P1,P1,P1,_,_,_,_},
    {_,P4,P4,_,G4,G4,G4,G4,G4,G4,G4,G4,G4,_,_,_},
    {_,P4,P4,G4,G4,G4,G4,G4,G4,G4,G4,G4,G5,G5,_,_},
    {_,P4,P4,P4,G4,G4,G4,G4,G4,G5,G5,G5,G5,G5,_,_},
  },
  {
    {_,_,_,_,_,G1,G1,G1,G1,G1,G1,G1,_,_,_,_},
    {_,_,_,G1,G1,G1,G2,G1,G1,G1,G1,G1,G1,_,_,_},
    {_,_,G1,G2,W,W,W,W,W,G2,G2,W,G2,W,_,_},
    {_,_,W,W,W,W,Y,W,W,W,W,W,W,W,W,_},
    {_,W,Y,W,Y,W,W,P2,P1,W,Y,W,P2,W,Y,W},
    {_,Y,W,W,Y,W,Y,P2,P1,W,Y,W,P1,P1,W,W},
    {W,W,W,P2,W,W,W,P1,P1,W,W,W,P1,P1,P1,W},
    {W,W,W,P1,P1,P1,W,P1,P1,W,P1,P1,P1,P1,P1,W},
    {W,W,W,P1,P1,P1,P1,P1,P1,P1,P1,P1,P1,P1,P1,W},
    {W,W,W,P1,P1,P1,P1,P2,P2,P1,P1,P1,P1,P1,P1,_},
    {W,W,W,P2,G3,G3,P1,P2,P2,P1,G3,G3,P3,P1,_,_},
    {_,W,W,P2,P2,P1,P1,P1,P1,P1,P1,P2,P2,P1,_,_},
    {_,P4,P4,_,P1,P1,P1,P1,P1,P1,P1,P1,_,_,_,_},
    {_,P4,P4,_,G4,G4,G4,G4,G4,G4,G4,G4,G4,_,_,_},
    {_,P4,P4,G4,G4,G4,G4,G4,G4,G4,G4,G4,G5,G5,_,_},
    {_,P4,P4,P4,G4,G4,G4,G4,G4,G5,G5,G5,G5,G5,_,_},
  },
};

int main(void)
{
  // ① テーマ曲を作って、裏で流す（& を付けると、鳴らしながら次に進む）
  char theme[] =
    "T150 @1 Q6 V8 O5 L8"
    "G4 > A G G4^8  E D C <G> D4 D4 E D C C4 E R1 R4 R8<"
    "G4 > A G G4^8  E D C <G> D4 D4 E D C C4 C "
    ;
  char sub[]=
    "T150 @1 Q6 V7 O4 L8"
    "R R R4 F1 G1 C1 C1"
    "F1 G1 C1 C1"
    ;
  mml_to_wav(theme, "theme.wav");
  mml_to_wav(sub, "sub.wav");
  system("afplay theme.wav & afplay sub.wav &");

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


// BGMソース　https://youtu.be/NmF29hzoIE4?si=KFKRY5bO8wfB51Fu