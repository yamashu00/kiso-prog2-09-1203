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
#define LOOPS  250      // 何コマ表示するか
#define SPEED  300000   // 1コマの表示時間（マイクロ秒。400000 = 0.4秒）

#define _ 252
#define K 22
#define L 113
#define G 71
#define D 28
#define F 230
#define S 223
#define W 231
#define P 217
#define V 94
#define Y 221
// _ 背景（水色）　K 黒　G 緑　W 白　D こい緑（芽）　B 紺（服）　R 赤（マント）

unsigned char dot[2][16][16] = {
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,K,K,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,K,L,L,K,_,_,_,_,_,_},
    {_,_,_,_,_,K,L,G,G,K,_,_,_,_,_,_},
    {_,_,_,_,K,K,G,G,G,K,K,_,_,_,_,_},
    {_,_,_,K,L,L,L,L,G,G,G,K,_,_,_,_},
    {_,_,K,L,G,G,G,G,G,D,D,D,K,_,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,F,F,K,F,F,K,F,F,S,K,_,_,_},
    {_,_,K,F,W,K,F,F,W,K,F,S,K,_,_,_},
    {_,_,K,P,F,K,F,F,K,F,P,S,K,_,_,_},
    {_,_,_,K,F,F,F,V,S,S,S,K,_,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,_,_,_,_,_},
    {_,_,_,K,L,G,G,G,D,K,_,K,K,_,_,_},
    {_,_,_,_,K,G,G,D,K,_,K,Y,Y,K,_,_},
    {_,_,_,_,K,K,_,K,K,_,_,K,K,_,_,_}
  },
  {
    {_,_,_,_,_,_,_,K,K,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,K,L,L,K,_,_,_,_,_,_},
    {_,_,_,_,_,K,L,G,G,K,_,_,_,_,_,_},
    {_,_,_,_,K,K,G,G,G,K,K,_,_,_,_,_},
    {_,_,_,K,L,L,L,L,G,G,G,K,_,_,_,_},
    {_,_,K,L,G,G,G,G,G,D,D,D,K,_,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,F,F,K,F,F,K,F,F,S,K,_,_,_},
    {_,_,K,F,W,K,F,F,W,K,F,S,K,_,_,_},
    {_,_,K,P,F,K,F,F,K,F,P,S,K,_,_,_},
    {_,_,_,K,F,F,F,V,S,S,S,K,_,K,K,_},
    {_,_,_,_,K,K,K,K,K,K,K,_,K,Y,Y,K},
    {_,_,_,K,L,G,G,G,D,K,K,K,K,Y,Y,K},
    {_,_,_,_,K,G,G,D,K,_,_,_,_,K,K,_},
    {_,_,_,K,K,_,_,_,K,K,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}
  }
};

int main(void)
{
  // ① テーマ曲を作って、裏で流す（& を付けると、鳴らしながら次に進む）
  
char theme[] =

    // 前奏：星がきらめくような音
    "T100 @1 Q7 V6 O5 L16 "
    "C E G >C E G E C "
    "<F A >C F E C <G B "
    "C E G >C E G >C G "
    "<E C <G E D G B >D "

    // 主旋律：きらきら星
    "O5 L4 V8 "
    "C C G G A A G2 "
    "F F E E D D C2 "
    "G G F F E E D2 "
    "G G F F E E D2 "
    "C C G G A A G2 "
    "F F E E D D C2 "

    // 間奏：華やかな装飾
    "O5 L16 V6 "
    "C E G >C E G E C "
    "<A >C E A G E C <A "
    "F A >C F A F C <A "
    "G B >D G B G D <B "

    // 主旋律：高音で繰り返す
    "O6 L4 V7 "
    "C C G G A A G2 "
    "F F E E D D C2 "
    "G G F F E E D2 "
    "G G F F E E D2 "
    "C C G G A A G2 "
    "F F E E D D C2 "

    // 後奏：静かに余韻を残す
    "T75 O5 L8 V5 "
    "C E G >C E G E C "
    "<F A >C E D <G B >D "
    "V3 C E G >C2 R2 "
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
