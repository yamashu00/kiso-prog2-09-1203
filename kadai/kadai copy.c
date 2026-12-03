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

#define _ 159
#define K 233
#define G 34
#define W 231
#define D 22
#define B 19
#define R 160
// _ 背景（水色）　K 黒　G 緑　W 白　D こい緑（芽）　B 紺（服）　R 赤（マント）

unsigned char dot[2][16][16] = {
  {
    {_,_,_,_,D,_,D,_,D,_,_,_,_,_,K,_},
    {_,_,_,_,_,D,D,D,_,_,_,_,_,K,W,K},
    {_,_,_,_,K,K,K,K,K,K,_,_,_,K,W,K},
    {_,_,K,K,G,G,G,G,G,G,K,K,_,K,W,K},
    {_,K,G,G,G,G,G,G,G,G,G,G,K,K,W,K},
    {_,K,G,G,K,G,G,G,G,K,G,G,K,K,W,K},
    {K,G,G,K,G,K,G,G,K,G,K,G,G,K,W,K},
    {K,G,G,G,K,W,W,W,W,K,G,G,G,K,W,K},
    {K,G,G,G,G,K,W,W,K,G,G,G,G,K,W,K},
    {_,K,G,G,G,G,K,K,G,G,G,G,K,K,W,K},
    {_,_,K,K,G,G,G,G,G,G,K,K,W,W,K,_},
    {_,R,R,K,B,W,B,B,W,B,K,W,K,_,_,_},
    {R,R,R,K,B,R,B,B,R,B,K,_,_,_,_,_},
    {_,R,R,K,B,B,B,B,B,B,K,_,_,_,_,_},
    {_,_,R,R,K,K,K,K,K,K,K,_,_,_,_,_},
    {_,_,_,_,_,K,W,K,K,W,K,_,_,_,_,_},
  },
  {
    {_,_,_,_,_,D,_,D,_,D,_,_,_,_,_,_},
    {_,_,_,_,_,D,D,D,_,_,_,_,_,_,K,_},
    {_,_,_,_,K,K,K,K,K,K,_,_,_,K,W,K},
    {_,_,K,K,G,G,G,G,G,G,K,K,_,K,W,K},
    {_,K,G,G,G,G,G,G,G,G,G,G,K,K,W,K},
    {_,K,G,G,K,G,G,G,G,K,G,G,K,K,W,K},
    {K,G,G,K,G,K,G,G,K,G,K,G,G,K,W,K},
    {K,G,G,G,K,G,G,G,G,K,G,G,G,K,W,K},
    {K,G,G,G,G,K,K,K,K,G,G,G,G,K,W,K},
    {_,K,G,G,G,G,G,G,G,G,G,G,K,K,W,K},
    {_,_,K,K,G,G,G,G,G,G,K,K,W,W,K,_},
    {_,R,R,K,B,W,B,B,W,B,K,W,K,_,_,_},
    {R,R,R,K,B,R,B,B,R,B,K,_,_,_,_,_},
    {_,R,R,K,B,B,B,B,B,B,K,_,_,_,_,_},
    {_,_,R,R,K,K,K,K,K,K,K,_,_,_,_,_},
    {_,_,_,_,_,K,W,K,K,W,K,_,_,_,_,_},
  },
};

int main(void)
{
  // ① テーマ曲を作って、裏で流す（& を付けると、鳴らしながら次に進む）
  char theme[] =
    "T150 @1 Q6 V8 O5 L8"
    "C E G >C4 <G4 E8"     // 前半
    "F A >C4 <B G E4."     // 後半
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
