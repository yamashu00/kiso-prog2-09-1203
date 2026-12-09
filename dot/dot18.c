// ==================================================
// 【種類】自主制作
//
// 【やること】
//   【自主制作のベース】バッファにためてから、まとめて画面に出す（ちらつきが減る）
//   ここから自由に改造してOK（生成AI使用OK）：色を変える／自分のキャラを描く／3枚以上にする など
//
// 【手順】
//   1. gcc dot18.c -o dot18 を実行し、./dot18 を実行して Enter を何回か押す
//   2. 配列や #define を書き換えて、自分の作品にする
//
// 【確認できたらOK】
//   ・自分で変えたところが表示に反映された
// ==================================================
#include <stdio.h>

#define _ 159
#define K 233
#define G 21
#define W 231
#define D 27
#define B 21
#define R 21
// _ 背景（水色）　K 黒　G 青　W 白　D 明るい青（芽）　B 青（服）　R 青（マント）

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
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));   /* 画面に出す前に、ためておく */

  for (int k = 0; k < 10; k++) {
    printf("\e[H\e[J\e[?7l");   // 画面消去
    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        int z = k % 2;   /* 0 と 1 を交互にする */
        int a = dot[z][y][x];
        printf("\e[48;5;%dm  \e[0m", a);
      }
      printf("\n");
    }
    fflush(stdout);   /* ためておいた分を、まとめて画面に出す */
    getchar();   // Enter キーを押すのを待つ
  }
  return 0;
}
