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

#define FRAMES 2
#define LOOPS 150
#define SPEED 600000

#define _ 189
#define K 233
#define P 211
#define W 231

// 背景：ラベンダー
// キャラクター：黒猫

unsigned char dot[2][16][16] = {
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,K,_,_,_,_,_,_,_,_,K,_,_,_},
    {_,_,_,K,P,_,_,_,_,_,_,P,K,_,_,_},
    {_,_,_,K,P,K,K,K,K,K,K,P,K,_,_,_},
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,K,K,K,_,_},
    {_,_,K,K,W,K,K,K,K,W,K,K,K,K,_,_},
    {_,_,K,K,W,K,K,K,K,W,K,K,K,K,_,_},
    {_,_,K,K,K,K,P,P,K,K,K,K,K,K,_,_},
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,_,_,_,K,K,K,K,K,K,_,_,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,_,_,K,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,_,K,K,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,K,K,_,_},
    {_,_,_,_,K,K,K,_,_,K,K,K,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
  },
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,K,_,_,_,_,_,_,_,_,K,_,_,_},
    {_,_,_,K,P,_,_,_,_,_,_,P,K,_,_,_},
    {_,_,_,K,P,K,K,K,K,K,K,P,K,_,_,_},
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,K,K,K,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,K,K,K,_,_},
    {_,_,K,K,W,W,K,K,W,W,K,K,K,K,_,_},
    {_,_,K,K,K,K,P,P,K,K,K,K,K,K,_,_},
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,_,_,_,K,K,K,K,K,K,_,_,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,_,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,_,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,K,K,K,_},
    {_,_,_,_,K,K,K,_,_,K,K,K,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
  },
};

int main(void)
{
  // きよしこの夜
  char theme[] =
    "T100 @4 Q8 V6 O4 L4"
    "G4. A8 G4 E2."
    "G4. A8 G4 E2."
    ">D2 D4 <B2."
    ">C2 C4 <G2."
    "A2 A4 >C4. <B8 A4"
    "G4. A8 G4 E2."
    "A2 A4 >C4. <B8 A4"
    "G4. A8 G4 E2."
    ">D2 D4 F4. D8 <B4"
    ">C2. E2."
    "C4 <G4 E4 G4. F8 D4"
    "C2."
    ;

  // 伴奏
  char bass[] =
    "T100 @0 Q8 V3 O3 L4"
    "C G E C G E"
    "C G E C G E"
    "G B D G B D"
    "C G E C G E"
    "F A C F A C"
    "C G E C G E"
    "F A C F A C"
    "C G E C G E"
    "G B D G B D"
    "C G E C G E"
    "C G E G B D"
    "C2."
    ;

  mml_to_wav(theme, "theme.wav");
  mml_to_wav(bass, "bass.wav");

  system("afplay theme.wav & afplay bass.wav &");
  // キャラクターのアニメーション
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  for (int k = 0; k < LOOPS; k++) {
    printf("\033[H\033[J\033[?7l");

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

  printf("\033[?7h");
  fflush(stdout);

  return 0;
}