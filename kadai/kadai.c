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
#define LOOPS 16
#define SPEED 400000

#define _ 153
#define O 208
#define K 47
#define G 15
#define H 7
#define B 0
#define R 9
#define T 94
#define C 180
#define M 71

unsigned char dot[2][16][16] = {
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,K,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,O,O,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,G,O,O,G,_,_,_,_,_,_},
    {_,_,_,_,_,G,H,H,H,H,G,_,_,_,_,_},
    {_,_,_,_,G,H,B,H,H,B,H,G,_,_,_,_},
    {_,_,_,_,G,H,H,H,H,H,H,G,_,_,_,_},
    {_,_,_,G,G,G,B,B,B,B,G,G,G,_,_,_},
    {_,_,G,H,H,H,H,H,H,H,H,H,H,G,_,_},
    {_,_,G,H,H,H,H,H,H,H,H,H,H,G,_,_},
    {_,_,M,R,R,R,H,H,H,H,R,R,R,M,_,_},
    {_,M,R,M,C,C,R,R,R,R,C,C,M,R,M,_},
    {_,M,M,B,C,C,C,T,T,C,C,C,B,M,M,_},
    {_,_,_,_,C,C,T,T,T,T,C,C,_,_,_,_},
    {_,_,_,_,C,C,C,T,T,C,C,C,_,_,_,_},
  },
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,K,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,O,O,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,G,O,O,G,_,_,_,_,_,_},
    {_,_,_,_,_,G,H,H,H,H,G,_,_,_,_,_},
    {_,_,_,_,G,H,B,H,H,B,H,G,_,_,_,_},
    {_,_,_,_,G,H,H,H,H,H,H,G,_,_,_,_},
    {_,_,_,G,G,G,B,B,B,B,G,G,G,_,_,_},
    {_,_,G,H,H,H,H,B,B,H,H,H,H,G,_,_},
    {_,_,G,H,H,H,H,B,B,H,H,H,H,G,_,_},
    {_,_,M,R,R,R,H,H,H,H,R,R,R,M,_,_},
    {_,M,R,M,C,C,R,R,R,R,C,C,M,R,M,_},
    {_,M,M,B,C,C,C,T,T,C,C,C,B,M,M,_},
    {_,_,_,_,C,C,T,T,T,T,C,C,_,_,_,_},
    {_,_,_,_,C,C,C,T,T,C,C,C,_,_,_,_},
  },
};

int main(void)
{
  // ① テーマ曲を作って、裏で流す（& を付けると、鳴らしながら次に進む）
  char theme[] =
  "T112 @1 Q7 V8 O5 L8"
  "F2 G4 F G"
  "A4 C6 A2"
  "G4 G4 F4 G4"
  "A2. R4"
  ;

mml_to_wav(theme, "theme.wav");
system("afplay theme.wav &");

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
