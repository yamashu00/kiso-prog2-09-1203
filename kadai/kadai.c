// プログラミングを紹介するキャラクター「プログラボット」
// アンテナと胸の黄色いボタンが目印。まばたきしながら手を振る。
// 絵もテーマ曲も、この課題のために作ったオリジナル作品。
// 実行方法: gcc kadai.c -o kadai && ./kadai
#include <unistd.h>
#include "../mml/mml_lib.h"

#define FRAMES 2
#define LOOPS 16
#define SPEED 400000

#define _  159  // 背景：水色
#define K  233  // 輪郭：黒
#define C   51  // 顔と手：明るい水色
#define W  231  // 目：白
#define B   27  // 体：青
#define Y  226  // アンテナとボタン：黄色

unsigned char dot[FRAMES][16][16] = {
  {
    {_,_,_,_,_,_,_,K,K,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,Y,Y,_,_,_,_,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,_,_,_,_},
    {_,_,_,K,C,C,C,C,C,C,C,C,K,_,_,_},
    {_,_,K,C,C,C,C,C,C,C,C,C,C,K,_,_},
    {_,_,K,C,C,W,K,W,C,C,W,K,W,K,_,_},
    {_,_,K,C,C,W,K,W,C,C,W,K,W,K,_,_},
    {_,_,K,C,C,C,C,C,C,C,C,C,C,K,_,_},
    {_,_,K,C,C,C,K,K,K,K,C,C,C,K,_,_},
    {_,_,_,K,C,C,C,C,C,C,C,C,K,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,_,_,_,_},
    {_,_,K,K,K,B,B,B,B,B,B,K,K,K,_,_},
    {_,K,C,C,K,B,B,Y,Y,B,B,K,C,C,K,_},
    {_,_,K,K,K,B,B,B,B,B,B,K,K,K,_,_},
    {_,_,_,_,K,K,K,_,_,K,K,K,_,_,_,_},
    {_,_,_,_,K,K,K,_,_,K,K,K,_,_,_,_},
  },
  {
    {_,_,_,_,_,_,_,K,K,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,Y,Y,_,_,_,_,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,_,_,_,_},
    {_,_,_,K,C,C,C,C,C,C,C,C,K,_,_,_},
    {_,_,K,C,C,C,C,C,C,C,C,C,C,K,_,_},
    {_,_,K,C,C,K,K,K,K,C,C,K,K,K,_,_},
    {_,_,K,C,C,C,C,C,C,C,C,C,C,K,_,_},
    {_,_,K,C,C,C,C,C,C,C,C,C,C,K,_,_},
    {_,_,K,C,C,C,K,K,K,K,C,C,C,K,_,_},
    {_,_,_,K,C,C,C,C,C,C,C,C,K,_,_,_},
    {_,_,_,_,K,K,K,K,K,K,K,K,_,_,K,K},
    {_,_,_,K,K,B,B,B,B,B,B,K,K,K,C,K},
    {_,_,K,C,K,B,B,Y,Y,B,B,K,_,_,K,K},
    {_,_,_,K,K,B,B,B,B,B,B,K,_,_,_,_},
    {_,_,_,_,K,K,K,_,_,K,K,K,_,_,_,_},
    {_,_,_,K,K,K,_,_,_,_,K,K,K,_,_,_},
  },
};

int main(void)
{
  // 電子音のような音色で、元気に動き出す様子を表した曲。
  char theme[] =
    "T140 @2 Q6 V4 O5 L8 "
    "C E G E D F A4 "
    "G E C D E G >C4 "
    "<A G E D C4 R4";
  mml_to_wav(theme, "theme.wav");
  system("afplay theme.wav &");

  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));
  for (int k = 0; k < LOOPS; k++) {
    printf("\e[H\e[J\e[?7l");
    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        printf("\e[48;5;%dm  \e[0m", dot[k % FRAMES][y][x]);
      }
      printf("\n");
    }
    fflush(stdout);
    usleep(SPEED);
  }
  printf("\e[?7h");  // 画面の自動折り返しを元に戻す
  return 0;
}
