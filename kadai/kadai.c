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
#define LOOPS  78       // 何コマ表示するか
#define SPEED  400000   // 1コマの表示時間（0.4秒）

#define _ 231
#define D 22
#define G 34
#define Y 227
#define R 196
#define O 220
// _ 背景（白） D 濃い緑 G 緑 Y 黄色 R 赤 O 金色

unsigned char dot[2][16][16] = {
  {
    {_,_,_,Y,Y,Y,_,_,_,_,Y,Y,Y,_,_,_},
    {_,_,_,Y,Y,Y,Y,_,_,Y,Y,Y,Y,_,_,_},
    {_,_,_,Y,Y,Y,Y,Y,Y,Y,Y,Y,Y,_,_,_},
    {_,_,_,D,Y,Y,Y,Y,Y,Y,Y,Y,D,_,_,_},
    {_,_,D,Y,Y,Y,Y,Y,Y,Y,Y,Y,Y,D,_,_},
    {_,D,Y,Y,Y,Y,D,D,D,D,Y,Y,Y,Y,D,_},
    {_,D,Y,Y,Y,D,D,D,D,D,D,Y,Y,Y,D,_},
    {D,D,G,G,D,D,D,_,_,D,D,D,G,G,D,D},
    {D,G,G,G,R,D,D,_,_,D,D,R,G,G,G,D},
    {D,G,Y,G,D,_,_,_,_,_,_,D,G,Y,G,D},
    {D,G,G,G,D,_,_,_,_,_,_,D,G,G,G,D},
    {_,D,G,G,Y,D,D,_,_,D,D,G,G,R,D,_},
    {_,D,G,G,G,G,D,_,_,D,G,Y,G,G,D,_},
    {_,_,D,R,G,G,G,D,D,G,G,G,G,D,_,_},
    {_,_,_,D,D,G,Y,G,G,G,R,D,D,_,_,_},
    {_,_,_,_,_,D,D,D,D,D,D,_,_,_,_,_},
  },
  {
    {_,_,_,Y,Y,Y,_,_,_,_,Y,Y,Y,_,_,_},
    {_,_,_,Y,Y,Y,Y,_,_,Y,Y,Y,Y,_,_,_},
    {_,_,_,Y,Y,Y,Y,O,O,Y,Y,Y,Y,_,_,_},
    {_,_,_,D,Y,Y,Y,O,O,Y,Y,Y,D,_,_,_},
    {_,_,D,Y,Y,Y,Y,O,O,Y,Y,Y,Y,D,_,_},
    {_,D,Y,Y,Y,Y,D,D,D,D,Y,Y,Y,Y,D,_},
    {_,D,Y,Y,Y,D,D,D,D,D,D,Y,Y,Y,D,_},
    {D,D,G,G,D,D,D,_,_,D,D,D,G,G,D,D},
    {D,G,G,G,Y,D,D,_,_,D,D,Y,G,G,G,D},
    {D,G,R,G,D,_,_,_,_,_,_,D,G,R,G,D},
    {D,G,G,G,D,_,_,_,_,_,_,D,G,G,G,D},
    {_,D,G,G,R,D,D,_,_,D,D,G,G,Y,D,_},
    {_,D,G,G,G,G,D,_,_,D,G,R,G,G,D,_},
    {_,_,D,Y,G,G,G,D,D,G,G,G,G,D,_,_},
    {_,_,_,D,D,G,R,G,G,G,Y,D,D,_,_,_},
    {_,_,_,_,_,D,D,D,D,D,D,_,_,_,_,_},
  },
};

int main(void)
{
  // ① 前期に作ったテーマ曲を裏で流す
  system("afplay music5.wav &");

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
