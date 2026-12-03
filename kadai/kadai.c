#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "../mml/mml_lib.h"

#define FRAMES 2        // 絵の枚数
#define LOOPS  16       // 何コマ表示するか
#define SPEED  400000   // 1コマの表示時間（マイクロ秒。400000 = 0.4秒）

#define _ 159  // 背景：水色
#define K 233  // 輪郭・目：黒
#define Y 227  // 髪：明るい黄色
#define G 221  // 髪の影：金色
#define H 230  // 髪のハイライト
#define S 223  // 肌色
#define W 231  // 白い服
#define P 255  // ズボン：薄いグレー
#define D 253  // 服の影
#define T 247  // ネクタイ：グレー

unsigned char dot[2][16][16] = {
  {
    // 1枚目：立っている
    {_,_,_,_,_,K,K,K,K,K,_,_,_,_,_,_},
    {_,_,_,K,K,Y,Y,Y,Y,Y,K,K,_,_,_,_},
    {_,_,K,Y,Y,Y,Y,Y,Y,Y,Y,Y,K,_,_,_},
    {_,_,K,H,Y,Y,Y,Y,Y,Y,Y,H,K,_,_,_},
    {_,_,K,G,H,H,K,Y,Y,H,H,G,K,_,_,_},
    {_,_,K,G,G,K,S,K,K,G,G,G,K,_,_,_},
    {_,_,_,K,K,K,S,S,S,K,K,K,_,_,_,_},
    {_,_,_,K,S,K,S,S,S,K,S,K,_,_,_,_},
    {_,_,_,K,K,S,S,S,S,S,K,K,_,_,_,_},
    {_,_,K,W,W,K,K,K,K,K,W,W,K,_,_,_},
    {_,K,W,K,W,W,P,T,P,W,D,K,W,K,_,_},
    {_,K,W,K,W,W,D,P,D,W,W,K,W,K,_,_},
    {_,K,S,K,W,W,D,D,D,W,W,K,S,K,_,_},
    {_,_,K,_,K,P,P,K,P,P,K,_,K,_,_,_},
    {_,_,_,_,K,P,P,K,P,P,K,_,_,_,_,_},
    {_,_,_,_,_,K,W,K,W,K,_,_,_,_,_,_},
  },
  {
    // 2枚目：少ししゃがむ
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,K,K,K,K,K,_,_,_,_,_,_},
    {_,_,_,K,K,Y,Y,Y,Y,Y,K,K,_,_,_,_},
    {_,_,K,Y,Y,Y,Y,Y,Y,Y,Y,Y,K,_,_,_},
    {_,_,K,H,Y,Y,Y,Y,Y,Y,Y,H,K,_,_,_},
    {_,_,K,G,H,H,K,Y,Y,H,H,G,K,_,_,_},
    {_,_,K,G,G,K,S,K,K,G,G,G,K,_,_,_},
    {_,_,_,K,K,K,S,S,S,K,K,K,_,_,_,_},
    {_,_,_,K,S,K,S,S,S,K,S,K,_,_,_,_},
    {_,_,_,K,K,S,S,S,S,S,K,K,_,_,_,_},
    {_,_,K,W,W,K,K,K,K,K,W,W,K,_,_,_},
    {_,K,W,K,W,W,P,T,P,W,D,K,W,K,_,_},
    {_,K,S,K,W,W,D,D,D,W,W,K,S,K,_,_},
    {_,_,K,_,K,P,P,K,P,P,K,_,K,_,_,_},
    {_,_,_,K,W,W,K,K,W,W,K,_,_,_,_,_},
  },
};
int main(void)
{
  // アラベスク第1番：冒頭10小節
  // T90：テンポ
  // 12：8分音符の三連符
  // ＋：シャープ
  // ^：同じ音をつなぐタイ

  // ① 主旋律
  char melody[] =
    "T90 @4 Q8 V5 "

    // 1小節目
    "O5 R4 C+12 E12 F+12 G+12 D+12 "
    "O4 B12 R4 "

    // 2小節目
    "O4 R4 A12 "
    "O5 C+12 D+12 E12 "
    "O4 B12 G+12 R4 "

    // 3小節目
    "O5 R4. C+4 E4 C+8 "

    // 4小節目
    "O5 C+4 C+4 E4 G+4 "

    // 5小節目
    "O5 G+4 G+2 G+12 F+12 E12 "

    // 6小節目
    "O5 R4 E12 F+12 C+12 E12 "
    "O4 B12 O5 C+12 "
    "O4 G+12 B12 F+12 "

    // 7小節目
    "O4 G+12 E12 G+12 D+2 C+4 "

    // 8小節目
    "O3 B8 R8 "
    "O5 E12 F+12 C+12 E12 "
    "O4 B12 O5 C+12 "
    "O4 G+12 B12 F+12 "

    // 9小節目
    "O4 G+12 E12 G+12 D+2 C+4 "

    // 10小節目
    "O3 B12 A12 B12 "
    "O4 C+4^8 E8 D+8 E8 "
    ;

  // ② 伴奏
  char bass[] =
    "T90 @0 Q8 V4 "

    // 1小節目
    "O4 C+12 E12 A12 R2 G+12 D+12 "
    "O3 B12 "

    // 2小節目
    "O3 A12 O4 C+12 F+12 R2 E12 "
    "O3 B12 G+12 "

    // 3小節目
    "O3 F+8 A8 O4 C+8 C+8 "
    "O3 E8 A8 O4 C+8 C+8 "

    // 4小節目
    "O3 D+8 G+8 B8 B8 "
    "C+8 G+8 O4 D+8 D+8 "

    // 5小節目
    "O2 B12 O3 F+12 A12 "
    "O4 C+12 D+12 F+12 A12 "
    "O5 C+12 D+12 C+12 "
    "O4 B12 A12 "

    // 6小節目
    "O2 E8 B8 O3 E8 G+8 B8 G+8 E8 O2 B8 "

    // 7小節目
    "O2 E8 O3 C+8 E8 G+8 "
    "O4 C+8 O3 G+8 E8 O2 B8 "

    // 8小節目
    "O2 E8 B8 O3 E8 G+8 B8 G+8 E8 O2 B8 "

    // 9小節目
    "O2 E8 O3 C+8 E8 G+8 "
    "O4 C+8 O3 G+8 E8 O2 B8 "

    // 10小節目
    "O2 F+8 O3 C+8 E8 F+8 A8 F+8 E8 C+8 "
    ;

  // それぞれの音声ファイルを作る
  mml_to_wav(melody, "arabesque_melody.wav");
  mml_to_wav(bass, "arabesque_bass.wav");

  // 音楽再生を別のプロセスに任せる
  pid_t player = fork();

  if (player < 0) {
    perror("fork");
    return 1;
  }

  if (player == 0) {
    int result = system(
      "afplay arabesque_melody.wav & "
      "afplay arabesque_bass.wav & "
      "wait"
    );
    _exit(result == 0 ? 0 : 1);
  }

  // キャラのアニメーション
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  int frame = 0;
  int status = 0;
  pid_t state;

  // 音楽が流れている間、動き続ける
  while ((state = waitpid(player, &status, WNOHANG)) == 0) {
    printf("\033[H\033[J");

    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        int color = dot[frame % FRAMES][y][x];
        printf("\033[48;5;%dm  \033[0m", color);
      }
      printf("\n");
    }

    fflush(stdout);
    frame = (frame + 1) % FRAMES;
    usleep(SPEED);
  }

  if (state < 0) {
    perror("waitpid");
    return 1;
  }

  return WIFEXITED(status) && WEXITSTATUS(status) == 0 ? 0 : 1;
}