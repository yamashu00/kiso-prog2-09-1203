// ==================================================
// 【種類】作成
//
// 【やること】
//   配列の中を数字ではなく文字（_ K G など）で書いた。#define で文字に色の番号を決めて、表示できるようにする
//   （前回の #define PI 3.14 と同じしくみ）
//
// 【手順】
//   1. 「/* ここに #define を書く */」の行に、7つの #define を書く
//        ・色の番号は自由。dot12 の表から選ぶ（例：#define G 70 は緑）
//        ・書く前はコンパイルエラーになる（_ や K が何かわからないため）
//   2. gcc dot15.c -o dot15 を実行し、./dot15 を実行する
//
// 【確認できたらOK】
//   ・自分で選んだ色で、すだちくんが表示された
//   ・#define の数字を変えると、色が変わった
// ==================================================
#include <stdio.h>

/* ここに #define を書く（_ K G W D B R の7つ） */
// _ 背景（水色）　K 黒　G 緑　W 白　D こい緑（芽）　B 紺（服）　R 赤（マント）

unsigned char dot[16][16] = {
    {_, _, _, _, D, _, D, _, D, _, _, _, _, _, K, _},
    {_, _, _, _, _, D, D, D, _, _, _, _, _, K, W, K},
    {_, _, _, _, K, K, K, K, K, K, _, _, _, K, W, K},
    {_, _, K, K, G, G, G, G, G, G, K, K, _, K, W, K},
    {_, K, G, G, G, G, G, G, G, G, G, G, K, K, W, K},
    {_, K, G, G, K, G, G, G, G, K, G, G, K, K, W, K},
    {K, G, G, K, G, K, G, G, K, G, K, G, G, K, W, K},
    {K, G, G, G, K, W, W, W, W, K, G, G, G, K, W, K},
    {K, G, G, G, G, K, W, W, K, G, G, G, G, K, W, K},
    {_, K, G, G, G, G, K, K, G, G, G, G, K, K, W, K},
    {_, _, K, K, G, G, G, G, G, G, K, K, W, W, K, _},
    {_, R, R, K, B, W, B, B, W, B, K, W, K, _, _, _},
    {R, R, R, K, B, R, B, B, R, B, K, _, _, _, _, _},
    {_, R, R, K, B, B, B, B, B, B, K, _, _, _, _, _},
    {_, _, R, R, K, K, K, K, K, K, K, _, _, _, _, _},
    {_, _, _, _, _, K, W, K, K, W, K, _, _, _, _, _},
};

int main(void)
{
  for (int y = 0; y < 16; y++)
  {
    for (int x = 0; x < 16; x++)
    {
      int a = dot[y][x];
      printf("\e[48;5;%dm", a);
      printf("%3d", a);
      printf("\e[0m");
    }
    printf("\n");
  }
  return 0;
}
