// 水族館の案内役「さくら」
// ひれやしっぽを使った魚の泳ぎ方を紹介するキャラクター。
// ドット絵とテーマ曲「うみのおさんぽ」は生成AIを使って制作した。
// 実行方法：gcc kadai.c -o kadai && ./kadai
#include <unistd.h>
#include "../mml/mml_lib.h"

#define FRAMES 3
#define LOOPS  32       // 曲に合わせて約6.4秒表示する
#define SPEED  200000   // 1コマは0.2秒（8分音符1つ分）

#define N 24    // 水の色
#define K 16    // 輪郭と顔
#define P 218   // 魚の体のピンク
#define H 225   // ハイライトの淡いピンク
#define D 205   // ひれ・しっぽ・ほおの濃いピンク
#define S 123   // 浮かぶ泡

static const unsigned char dot[FRAMES][16][16] = {
  { // しっぽを広げる
    {N,N,N,N,N,N,N,N,N,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,S,N,N,N},
    {N,N,N,N,N,N,N,K,K,N,N,S,N,S,N,N},
    {N,N,N,N,N,N,K,D,D,K,N,N,S,N,N,N},
    {N,K,K,N,N,N,K,D,D,H,K,K,N,N,N,N},
    {N,K,D,K,N,K,P,H,H,H,P,P,K,N,N,S},
    {N,K,D,D,K,P,P,P,P,P,K,H,P,K,N,N},
    {N,N,K,D,K,P,P,D,P,P,K,K,P,P,K,N},
    {N,N,K,D,K,P,D,H,D,P,P,P,D,K,K,N},
    {N,K,D,D,K,K,P,D,D,P,P,P,P,K,N,N},
    {N,K,D,K,N,N,K,D,D,D,D,K,K,N,N,N},
    {N,K,K,N,N,N,N,K,D,K,K,N,N,N,N,N},
    {N,N,N,N,S,N,N,K,K,N,N,N,N,N,N,N},
    {N,N,N,N,N,S,N,N,N,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,N,N,N,N},
  },
  { // 少し浮かびながらしっぽを振る
    {N,N,N,N,N,N,N,N,N,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,S,N,N,N},
    {N,N,N,N,N,N,N,K,K,N,N,S,N,S,N,N},
    {N,K,K,N,N,N,K,D,D,K,N,N,S,N,N,N},
    {N,K,D,K,N,N,K,D,D,H,K,K,N,N,N,N},
    {N,K,D,D,K,K,P,H,H,H,P,P,K,N,N,S},
    {N,N,K,D,K,P,P,P,P,P,K,H,P,K,N,N},
    {N,N,K,D,K,P,P,D,P,P,K,K,P,P,K,N},
    {N,K,D,D,K,P,D,H,D,P,P,P,D,K,K,N},
    {N,K,K,K,N,K,P,D,D,P,P,P,P,K,N,N},
    {N,N,N,N,N,N,K,D,D,D,D,K,K,N,N,N},
    {N,N,N,N,N,N,N,K,D,K,K,N,N,N,N,N},
    {N,N,N,N,S,N,N,K,K,N,N,N,N,N,N,N},
    {N,N,N,N,N,S,N,N,N,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,N,N,N,N},
  },
  { // しっぽを下に振る
    {N,N,N,N,N,N,N,N,N,N,N,N,S,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,S,N,S,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,S,N,N,N},
    {N,N,N,N,N,N,N,K,K,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,K,D,D,K,N,N,N,N,N,S},
    {N,N,N,N,N,N,K,D,D,H,K,K,N,N,N,N},
    {N,K,K,K,N,K,P,H,H,H,P,P,K,N,S,N},
    {N,K,D,D,K,P,P,P,P,P,K,H,P,K,N,N},
    {N,N,K,D,K,P,P,D,P,P,K,K,P,P,K,N},
    {N,N,K,D,K,P,D,H,D,P,P,P,D,K,K,N},
    {N,K,D,D,K,K,P,D,D,P,P,P,P,K,N,N},
    {N,K,D,K,S,N,K,D,D,D,D,K,K,N,N,N},
    {N,K,D,K,N,S,N,K,D,K,K,N,N,N,N,N},
    {N,K,K,N,N,N,N,K,K,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,N,N,N,N},
    {N,N,N,N,N,N,N,N,N,N,N,N,N,N,N,N},
  },
};

int main(void)
{
  const char theme[] =
    "T150 @4 Q7 V4 O4 L8 "
    "C E G4 E G >C4 "     // 浮かび上がるように音を上げる
    "D C <A4 G E D4 "    // 低い音へ戻る
    "C E G4 A G >E4 "    // もう一度、音を上げる
    "D C <G4 >C2";       // 最後のドを長く伸ばす
  mml_to_wav(theme, "theme.wav");
  system("afplay theme.wav &");

  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  for (int k = 0; k < LOOPS; k++) {
    printf("\033[H\033[J\033[?7l");   // 画面を消去して折り返しを止める
    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        int color = dot[k % FRAMES][y][x];
        printf("\033[48;5;%dm  \033[0m", color);
      }
      printf("\n");
    }
    fflush(stdout);
    usleep(SPEED);
  }
  printf("\033[?7h");   // 折り返しを戻す
  return 0;
}
