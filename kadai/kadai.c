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
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define FRAMES 2        // 絵の枚数
#define LOOPS  32       // 何コマ表示するか
#define SPEED  250000   // 1コマの表示時間（マイクロ秒。400000 = 0.4秒）

#define _ 159
#define K 233
#define O 215
#define W 231
#define P 218
// _ 背景（水色） K 黒 O オレンジ W 白 P ピンク

unsigned char dot[2][16][16] = {
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,K,_,_,K,_,_},
    {_,_,K,K,_,_,_,_,_,K,O,K,K,O,K,_},
    {_,K,O,O,K,_,_,_,_,K,P,O,O,O,K,_},
    {_,K,O,K,_,_,_,_,K,O,O,O,O,W,K,_},
    {_,K,O,K,_,_,_,_,K,O,O,O,W,K,W,K},
    {_,K,O,O,K,K,K,K,O,O,O,W,W,W,P,K},
    {_,_,K,O,O,O,O,W,W,W,W,W,W,W,K,_},
    {_,_,_,K,O,O,O,W,W,W,W,W,K,K,_,_},
    {_,_,_,K,W,W,W,W,W,W,W,K,_,_,_,_},
    {_,_,_,K,W,W,W,W,W,W,W,K,_,_,_,_},
    {_,_,K,W,K,K,K,K,K,W,K,_,_,_,_,_},
    {_,_,K,W,K,_,_,_,_,K,W,K,_,_,_,_},
    {_,_,K,K,K,_,_,_,_,K,K,K,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
  },
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,K,_,_,K,_,_},
    {_,_,_,_,_,_,_,_,_,K,O,K,K,O,K,_},
    {_,K,K,_,_,_,_,_,_,K,P,O,O,O,K,_},
    {K,O,O,K,_,_,_,_,K,O,O,O,O,W,K,_},
    {K,O,K,_,_,_,_,_,K,O,O,O,W,K,W,K},
    {K,O,K,_,K,K,K,K,O,O,O,W,W,W,P,K},
    {_,K,K,K,O,O,O,W,W,W,W,W,W,W,K,_},
    {_,_,_,K,O,O,O,W,W,W,W,W,K,K,_,_},
    {_,_,_,K,W,W,W,W,W,W,W,K,_,_,_,_},
    {_,_,_,K,W,W,W,W,W,W,W,K,_,_,_,_},
    {_,_,_,K,W,K,K,K,K,K,W,K,_,_,_,_},
    {_,_,_,_,K,W,K,_,K,W,K,_,_,_,_,_},
    {_,_,_,_,K,K,K,_,K,K,K,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
  },
};
void mix_wav(const char *main_path,
             const char *sub_path,
             const char *out_path,
             int loops)
{
    FILE *f1 = fopen(main_path, "rb");
    FILE *f2 = fopen(sub_path, "rb");

    if (f1 == NULL || f2 == NULL) {
        printf("WAVファイルを開けません\n");
        if (f1) fclose(f1);
        if (f2) fclose(f2);
        exit(1);
    }

    // mainの音声データの長さを取得
    fseek(f1, 0, SEEK_END);
    size_t n1 = (ftell(f1) - 44) / 2;

    // subの音声データの長さを取得
    fseek(f2, 0, SEEK_END);
    size_t n2 = (ftell(f2) - 44) / 2;

    // ヘッダーを飛ばす
    fseek(f1, 44, SEEK_SET);
    fseek(f2, 44, SEEK_SET);

    // 音声データを格納する配列
    int16_t *mix = calloc(n1 * loops, sizeof(int16_t));

    if (mix == NULL) {
        fclose(f1);
        fclose(f2);
        exit(1);
    }

    // 1周分の音声を合成する
    for (size_t i = 0; i < n1; i++) {
        int16_t a = 0;
        int16_t b = 0;

        fread(&a, 2, 1, f1);

        // subが終了したら無音にする
        if (i < n2) {
            fread(&b, 2, 1, f2);
        }

        mix[i] = ((int)a + (int)b) / 2;
    }

    // 合成した音声を繰り返す
    for (int k = 1; k < loops; k++) {
        memcpy(mix + k * n1, mix,
               n1 * sizeof(int16_t));
    }

    // mml_lib.hの関数を利用する
    write_wav(out_path, mix, n1 * loops);

    fclose(f1);
    fclose(f2);
    free(mix);
}

int main(void)
{
  // ① テーマ曲を作って、裏で流す（& を付けると、鳴らしながら次に進む）
  char theme_main[] = "T140 q5 o3 G4 G8 B-8 o4 C8 C16 o3 B-16 q5 G8 o4 q5 C8 o3 F8 o4 C8 o3 B-8 o4 C8 o3 q5 F8 r4";
  char theme_sub[] = "T140 q5 o3 e-4 o2 c8 o3 e-8 f8 o2 c8 r4 q5 b-4 r4 q5 a4 r4 ";

char mml1[8192] = "";
char mml2[8192] = "";

// 1周分のWAVファイルを作成
mml_to_wav(theme_main, "mml1.wav");
mml_to_wav(theme_sub, "mml2.wav");

// 合成して5回繰り返す
mix_wav("mml1.wav", "mml2.wav", "loop.wav", 5);

// 再生する
system("afplay loop.wav &");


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
