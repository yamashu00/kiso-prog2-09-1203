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
#include "pikachu_sprites.h"

#define FRAMES 7        // 絵の枚数
#define LOOPS  35       // 何コマ表示するか
#define SPEED  500000   // 1コマの表示時間（マイクロ秒。400000 = 0.4秒）

static const uint8_t (*dot[FRAMES])[PIKACHU_WIDTH] = {
  pikachu_original,
  pikachu_hoenn,
  pikachu_sinnoh,
  pikachu_unova,
  pikachu_kalos,
  pikachu_alola,
  pikachu_partner,
};

static void play_theme(void);

int main(void)
{
  // ① テーマ曲を作って、裏で流す（& を付けると、鳴らしながら次に進む）
  play_theme();

  // ② キャラのアニメを表示する
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  for (int k = 0; k < LOOPS; k++) {
    printf("\e[H\e[J\e[?7l");   // 画面消去
    for (int y = 0; y < PIKACHU_HEIGHT; y++) {
      for (int x = 0; x < PIKACHU_WIDTH; x++) {
        int color = dot[k % FRAMES][y][x];
        if (pikachu_palette[color][3] == 0) {
          printf("  ");
        } else {
          printf("\e[48;2;%d;%d;%dm  \e[0m",
                 pikachu_palette[color][0],
                 pikachu_palette[color][1],
                 pikachu_palette[color][2]);
        }
      }
      printf("\n");
    }
    fflush(stdout);
    usleep(SPEED);   // 少し待ってから次のコマへ
  }
  return 0;
}

// ① テーマ曲のMML
// Tはテンポ、@は音色、Qは音を鳴らす長さの割合。
// Vは音量、Oはオクターブ、Lは省略時の音符の長さ。
// 使い方は mml/README.md を参照。
static const char theme1[] =
  "T120 @4 V7 Q7 L8 "
  "O6 G16 D16 G16 D16 R4 " 
  "O5 G R G R  G R G R  G R G R  G R A4 "   
  "G R G R  G R G R  G R G R  G R B4 " 
  "A R A R  A R A R  A R A R  A R B4 "                
  "A R A R  A R A R  A R A R  A R >C+4 "
  "O6 F12 F12 F12 D12 D12 F12 E2";          // 終わりのフレーズ

static const char theme2[] =
  "T120 @4 V5 Q7 L8 "
  "O5 G16 D16 G16 D16 R4 "
  "C R D R  C R D R  C R D R  C R F+4 "
  "C R D R  C R D R  C R D R  C R F+4 "
  "D R E R  D R E R  D R E R  D R G+4 "
  "D R E R  D R E R  D R E R  D R G+4";

static const char theme3[] =
  "T120 @4 V6 Q7 L8 "
  "O2 C16 G16 C16 G16 R4 "
  "O1 A R >D R  <A R >D R  <A R >D R  <A R >A4 "
  "<A R >D R  <A R >D R  <A R >D R  <A R >A4 "
  "<B R >E R  <B R >E R  <B R >E R  <B R >B4 "
  "<B R >E R  <B R >E R  <B R >E R  <B R O3 C+4";

static void play_theme(void)
{
  mml_to_wav(theme1, "theme1.wav");
  mml_to_wav(theme2, "theme2.wav");
  mml_to_wav(theme3, "theme3.wav");
  system("afplay theme1.wav & afplay theme2.wav & afplay theme3.wav &");
}
