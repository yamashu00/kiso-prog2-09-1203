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

#define _ 231
#define K 235
#define B 110
#define H 153
#define D 67
#define M 131
#define T 217
#define N 229
#define R 160

unsigned char dot[2][16][16] = {
  // 1枚目：口を開ける
  {
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,H,H,H,H,H,B,B,B,B,B,K,_,_},
    {_,K,H,H,H,H,B,B,B,B,B,B,B,B,K,_},
    {_,K,H,H,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,H,H,K,K,B,B,B,B,K,K,B,B,K,_},
    {_,K,B,B,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,B,B,K,K,K,K,K,K,K,K,B,B,K,_},
    {_,K,B,K,M,M,M,M,M,M,M,M,K,B,K,_},
    {_,K,B,K,M,T,N,T,N,T,N,M,K,B,K,_},
    {K,B,B,K,R,R,N,R,N,R,N,R,K,B,B,K},
    {K,B,H,K,R,R,R,R,R,R,R,R,K,H,B,K},
    {K,B,H,B,K,R,R,R,R,R,R,K,B,H,B,K},
    {K,B,B,B,K,R,R,R,R,R,R,K,B,B,B,K},
    {K,D,B,B,B,K,R,R,R,R,K,B,B,B,D,K},
    {K,D,D,B,B,B,K,K,K,K,B,B,B,D,D,K},
    {_,K,K,K,K,K,K,K,K,K,K,K,K,K,K,_},
  },
  // 2枚目：ラーメンをすする
  {
    {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
    {_,_,K,H,H,H,H,H,B,B,B,B,B,K,_,_},
    {_,K,H,H,H,H,B,B,B,B,B,B,B,B,K,_},
    {_,K,H,H,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,H,H,K,K,B,B,B,B,K,K,B,B,K,_},
    {_,K,B,B,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,B,B,B,B,B,B,B,B,B,B,B,B,K,_},
    {_,K,B,B,B,K,K,K,K,K,K,B,B,B,K,_},
    {_,K,B,B,B,B,B,N,B,N,B,B,B,B,K,_},
    {K,B,B,K,R,R,R,N,R,N,R,R,K,B,B,K},
    {K,B,H,K,R,R,R,R,R,R,R,R,K,H,B,K},
    {K,B,H,B,K,R,R,R,R,R,R,K,B,H,B,K},
    {K,B,B,B,K,R,R,R,R,R,R,K,B,B,B,K},
    {K,D,B,B,B,K,R,R,R,R,K,B,B,B,D,K},
    {K,D,D,B,B,B,K,K,K,K,B,B,B,D,D,K},
    {_,K,K,K,K,K,K,K,K,K,K,K,K,K,K,_},
  },
};

int main(void)
{
    for (int k = 0; k < 10; k++) {
        printf("\033[H\033[J");

        int z = k % 2;

        for (int y = 0; y < 16; y++) {
            for (int x = 0; x < 16; x++) {
                int a = dot[z][y][x];
                printf("\033[48;5;%dm  \033[0m", a);
            }
            printf("\n");
        }

        fflush(stdout);
        getchar();
    }

    return 0;
}