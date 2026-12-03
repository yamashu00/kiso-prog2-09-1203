// ==================================================
// 【課題】キャラとテーマ曲を作ろう（このファイルがベース）
//
// 【これは何？】
//   キャラのドット絵アニメと、テーマ曲（MML）を同時に流す見本。
//   虫取りをするキャラの4コマを順番に表示する。
//
// 【動かし方】
//   cd kadai
//   gcc kadai.c -o kadai && ./kadai
//     → 曲が流れて、キャラが自動で動く（止めるときは control＋C）
//
// 【書き換えるところ】
//   ① テーマ曲：下の theme[] と theme_back[] の MML（mml/README.md の早見表を見る）
//   ② 色：#define の数字（dot/dot12.c で256色の見本が見られる）
//   ③ キャラ：配列 dot の中身（25×25の4枚。枚数は FRAMES、大きさは DOT_SIZE）
//   ④ 動きの速さ：SPEED（1コマを表示する時間。ミリ秒）
//
// 【自分で決めること】
//   ・何を紹介するキャラにする？（場所・人・もの・自分の好きなこと…なんでもOK）
//   ・そのキャラに合う曲は、どんな感じ？（速さ・音色・明るい／暗い）
// ==================================================
#include <errno.h>
#include <poll.h>
#include <time.h>
#include "../mml/mml_lib.h"

#define FRAMES 4     // 絵の枚数
#define DOT_SIZE 25  // 1コマの縦・横のドット数
#define SPEED 400    // 1コマの表示時間（ミリ秒。400 = 0.4秒）

#define _ 159 // 背景（水色）
#define K 234 // 輪郭・目
#define H 238 // 髪
#define S 223 // 肌
#define Y 222 // 麦わら帽子
#define A 179 // 帽子の影
#define R 131 // 帽子の帯
#define P 174 // 口
#define B 67  // ズボン・靴
#define W 231 // シャツ・靴下
#define C 195 // 網・かごの淡い水色
#define N 249 // 網の灰色
#define G 107 // かご・肩ひもの緑
#define V 65  // かご・肩ひもの影
#define T 137 // 網の柄

unsigned char dot[FRAMES][DOT_SIZE][DOT_SIZE] = {
    {
        // 1枚目
        {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, K, K, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, K, N, C, N, C, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, N, C, N, W, C, W, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, N, C, N, W, C, N, W, K, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, K, N, W, W, K, K, K, _, _, K, K, K, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, T, K, K, K, _, _, _, K, K, Y, Y, Y, K, K, _, _, _, _, _, _, _},
        {_, _, _, K, T, K, _, _, K, K, R, Y, Y, Y, Y, Y, K, _, _, _, _, _, _, _, _},
        {_, _, K, T, K, K, K, Y, Y, Y, R, R, R, Y, Y, Y, K, _, _, _, _, _, _, _, _},
        {_, _, K, T, K, _, K, A, Y, Y, Y, Y, R, R, R, R, Y, K, _, _, _, _, _, _, _},
        {_, _, K, S, S, K, _, K, S, S, H, H, Y, Y, Y, Y, R, R, A, K, _, _, _, _, _},
        {_, _, K, S, S, S, K, _, K, S, K, S, S, H, H, H, K, A, Y, K, _, _, _, _, _},
        {_, _, K, T, K, S, S, K, S, S, S, S, S, H, H, H, K, K, K, _, _, _, _, _, _},
        {_, _, K, K, _, K, S, S, K, K, P, S, S, S, K, K, K, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, _, K, S, S, K, K, G, V, K, K, W, K, S, S, K, _, _, _, _, _},
        {_, _, _, _, _, _, _, K, K, W, W, K, V, G, W, W, W, K, S, S, S, K, _, _, _},
        {_, _, _, _, _, _, _, _, K, W, W, W, W, K, V, G, K, W, G, K, K, S, S, K, _},
        {_, _, _, _, _, _, _, _, _, K, W, W, W, W, K, G, G, V, G, V, G, K, S, S, K},
        {_, _, _, _, _, _, _, _, _, K, W, W, W, B, K, C, C, C, N, K, _, K, K, K, _},
        {_, _, _, _, _, _, _, _, K, B, B, B, B, K, K, C, C, C, K, S, S, W, K, B, K},
        {_, _, _, _, _, _, _, _, K, S, B, B, K, K, B, B, K, S, S, S, S, K, W, B, K},
        {_, _, _, _, _, _, _, K, S, S, K, _, _, K, B, B, K, S, S, S, K, K, B, W, K},
        {_, _, _, _, _, _, K, W, W, K, _, _, _, _, K, K, K, K, K, K, _, _, K, K, _},
        {_, _, _, K, W, B, B, W, B, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, K, K, K, K, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    },
    {
        // 2枚目
        {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, K, K, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, K, N, C, N, C, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, N, C, N, W, C, W, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, N, C, N, W, C, N, W, K, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, K, N, W, W, K, K, K, _, _, K, K, K, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, T, K, K, K, _, _, _, K, K, Y, Y, Y, K, K, _, _, _, _, _, _, _},
        {_, _, _, K, T, K, _, _, K, K, R, Y, Y, Y, Y, Y, K, _, _, _, _, _, _, _, _},
        {_, _, K, T, K, K, K, Y, Y, Y, R, R, R, Y, Y, Y, K, _, _, _, _, _, _, _, _},
        {_, _, K, T, K, _, K, A, Y, Y, Y, Y, R, R, R, R, Y, K, _, _, _, _, _, _, _},
        {_, _, K, S, S, K, _, K, S, S, H, H, Y, Y, Y, Y, R, R, A, K, _, _, _, _, _},
        {_, _, K, S, S, S, K, _, K, S, K, S, S, H, H, H, K, A, Y, K, _, _, _, _, _},
        {_, _, K, T, K, S, S, K, S, S, S, S, S, H, H, H, K, K, K, _, _, _, _, _, _},
        {_, _, K, K, _, K, S, S, K, K, P, S, S, S, K, K, K, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, K, S, K, W, W, K, G, W, K, K, K, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, K, S, S, K, K, K, W, W, W, W, K, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, K, S, S, S, S, K, W, W, W, K, G, K, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, K, K, S, S, K, K, G, V, W, K, V, G, G, K, _, _, _, _, _, _},
        {_, _, _, _, _, _, K, S, S, B, B, K, W, V, G, G, V, G, V, G, K, _, _, _, _},
        {_, _, _, _, _, _, K, S, S, K, B, B, B, K, K, G, C, C, N, C, K, _, _, _, _},
        {_, _, _, _, _, K, K, W, W, K, K, K, K, B, B, C, C, C, K, S, S, K, _, _, _},
        {_, _, _, _, K, W, B, B, B, K, _, _, K, B, B, B, K, S, S, W, W, K, _, _, _},
        {_, _, _, _, _, K, K, K, K, K, _, _, _, K, K, K, K, S, S, W, K, B, B, K, _},
        {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, K, K, K, B, W, B, K, _},
        {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, K, K, K, _},
    },
    {
        // 3枚目
        {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, K, K, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, K, N, C, N, C, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, N, C, N, W, C, W, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, N, C, N, W, C, N, W, K, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, K, N, W, W, K, K, K, _, _, K, K, K, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, T, K, K, K, _, _, _, K, K, Y, Y, Y, K, K, _, _, _, _, _, _, _},
        {_, _, _, K, T, K, _, _, K, K, R, Y, Y, Y, Y, Y, K, _, _, _, _, _, _, _, _},
        {_, _, K, T, K, K, K, Y, Y, Y, R, R, R, Y, Y, Y, K, _, _, _, _, _, _, _, _},
        {_, _, K, T, K, _, K, A, Y, Y, Y, Y, R, R, R, R, Y, K, _, _, _, _, _, _, _},
        {_, _, K, S, S, K, _, K, S, S, H, H, Y, Y, Y, Y, R, R, A, K, _, _, _, _, _},
        {_, _, K, S, S, S, K, _, K, S, K, S, S, H, H, H, K, A, Y, K, _, _, _, _, _},
        {_, _, K, T, K, S, S, S, S, S, S, S, S, H, H, H, K, K, K, _, _, _, _, _, _},
        {_, _, K, K, _, K, S, S, K, K, P, S, S, S, K, K, K, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, _, K, S, S, K, K, W, G, W, K, K, S, S, K, _, _, _, _, _, _},
        {_, _, _, _, _, _, _, K, K, W, W, W, V, G, W, W, K, S, S, S, K, _, _, _, _},
        {_, _, _, _, _, _, _, _, K, W, W, W, W, K, V, G, W, G, G, K, K, S, S, K, _},
        {_, _, _, _, _, _, _, _, _, K, W, W, W, W, K, G, G, V, G, V, K, K, S, S, K},
        {_, _, _, _, _, _, _, _, _, K, W, W, W, B, K, C, C, C, N, K, K, K, K, _, _},
        {_, _, _, _, _, _, _, _, K, B, B, B, B, K, K, C, C, C, K, S, S, W, K, B, K},
        {_, _, _, _, _, _, _, _, K, S, B, K, K, K, B, B, K, S, S, S, S, K, B, W, K},
        {_, _, _, _, _, _, _, K, S, S, K, _, _, K, B, B, K, S, S, S, K, K, B, B, K},
        {_, _, _, _, _, _, K, W, W, K, _, _, _, _, K, K, K, K, K, K, _, _, K, K, _},
        {_, _, _, K, W, B, B, W, B, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, K, K, K, K, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    },
    {
        // 4枚目
        {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, K, K, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, K, N, C, N, C, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, N, C, N, W, C, W, K, K, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, N, C, N, W, C, N, W, K, _, _, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, K, N, W, W, K, K, K, _, _, K, K, K, _, _, _, _, _, _, _, _, _},
        {_, _, _, K, T, K, K, K, _, _, _, K, K, Y, Y, Y, K, K, _, _, _, _, _, _, _},
        {_, _, _, K, T, K, _, _, K, K, R, Y, Y, Y, Y, Y, K, _, _, _, _, _, _, _, _},
        {_, _, K, T, K, K, K, Y, Y, Y, R, R, R, Y, Y, Y, K, _, _, _, _, _, _, _, _},
        {_, _, K, T, K, _, K, A, Y, Y, Y, Y, R, R, R, R, Y, K, _, _, _, _, _, _, _},
        {_, _, K, S, S, K, _, K, S, S, H, H, Y, Y, Y, Y, R, R, A, K, _, _, _, _, _},
        {_, _, K, S, S, S, K, _, K, S, K, S, S, H, H, H, K, A, Y, K, _, _, _, _, _},
        {_, _, K, T, K, S, S, K, S, S, S, S, S, H, H, H, K, K, K, _, _, _, _, _, _},
        {_, _, K, K, _, K, S, S, K, K, P, S, S, S, K, K, K, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, _, K, S, S, K, W, W, G, K, K, K, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, K, S, K, K, S, K, W, W, W, W, K, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, K, S, S, S, S, K, W, W, W, K, G, K, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, _, K, K, S, S, K, K, G, V, W, K, V, G, G, K, _, _, _, _, _, _},
        {_, _, _, _, _, K, S, S, B, B, K, W, V, G, G, V, G, V, G, K, _, _, _, _, _},
        {_, _, _, _, K, S, S, K, B, B, B, K, K, G, C, C, N, C, K, _, _, _, _, _, _},
        {_, _, _, _, K, S, W, K, K, K, K, B, B, C, C, C, K, K, S, K, _, _, _, _, _},
        {_, _, K, K, W, B, B, K, _, _, _, K, B, B, B, K, K, S, S, S, S, W, K, _, _},
        {_, _, _, K, W, B, B, K, _, _, _, _, _, K, K, K, K, S, S, S, K, B, B, K, _},
        {_, _, _, _, K, K, K, K, _, _, _, _, _, _, _, _, _, _, _, K, B, B, W, K, _},
        {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, K, K, K, _, _},
    },
};

static int64_t monotonic_ms(void)
{
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  return (int64_t)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

int main(void)
{
  // ① 真夏の虫取りダッシュ！ BPM 152、ハ長調、4/4拍子、16小節を1周
  // 主旋律（楽譜の上段）
  char theme[] =
      "T152 @4 V5 Q6 L8 "
      "O4 G > E D C < G4 E G "     // 1
      "O4 A > F E D C4. R "        // 2
      "O5 D E F A G4 D4 "          // 3
      "O5 E D C < A G4. R "        // 4
      "O4 G > E D C < G4 > C E "   // 5
      "O5 A G E C D4 F4 "          // 6
      "O5 E G > C < G E D C D "    // 7
      "O5 C2 R2 "                  // 8
      "O4 A > C F E D C < A > C "  // 9
      "O4 G > C E D C4 < G4 "      // 10
      "O4 A > D F E D C < A > D "  // 11
      "O4 B > D G4 F E D4 "        // 12
      "O4 G > E D C < G4 E G "     // 13
      "O4 A > F E D C4 < A4 "      // 14
      "O4 G > C E G A G E D "      // 15
      "O5 C4 G > C4. R4";          // 16

  // 副旋律（楽譜の下段）
  char theme_back[] =
      "T152 @0 V3 Q7 L4 "
      "O3 C G E G "        // 1
      "O3 F > C < A > C "  // 2
      "O3 D A G B "        // 3
      "O3 C E G B "        // 4
      "O3 C G E G "        // 5
      "O3 A E F > C "      // 6
      "O3 G E G D "        // 7
      "O3 C G8 E8 C G "    // 8
      "O3 F > C < F > C "  // 9
      "O3 C G C G "        // 10
      "O3 D A D A "        // 11
      "O3 G D G8 A8 B "    // 12
      "O3 C G E G "        // 13
      "O3 F > C < A > C "  // 14
      "O3 G E G B "        // 15
      "O3 C G8 > C4. R4";  // 16

  // 2声部を同じ時刻から重ね、アニメの裏で再生する。
  const char *const parts[] = {theme, theme_back};
  size_t samples = mml_tracks_to_wav(parts, sizeof(parts) / sizeof(parts[0]), "theme.wav");
  int64_t duration_ms = (samples * 1000ULL + SR - 1) / SR;
  if (duration_ms == 0)
    return EXIT_SUCCESS;

  // ② キャラのアニメを表示する
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  FILE *player = popen("afplay theme.wav >&2; exit $?", "r");
  if (player == NULL)
  {
    perror("popen");
    return EXIT_FAILURE;
  }

  // 曲尺の終わりでは、最後のコマを残り時間だけ表示する。
  struct pollfd playback = {.fd = fileno(player), .events = POLLIN};
  int playback_event = 0;
  int64_t next_frame_ms = monotonic_ms();
  int64_t end_ms = next_frame_ms + duration_ms;
  int frame = 0;
  while (playback_event == 0 && monotonic_ms() < end_ms)
  {
    printf("\e[H\e[J\e[?7l"); // 画面消去
    for (int y = 0; y < DOT_SIZE; y++)
    {
      for (int x = 0; x < DOT_SIZE; x++)
      {
        int a = dot[frame][y][x];
        printf("\e[48;5;%dm  \e[0m", a);
      }
      printf("\n");
    }
    fflush(stdout);
    frame = (frame + 1) % FRAMES;

    next_frame_ms += SPEED;
    int64_t wake_ms = next_frame_ms < end_ms ? next_frame_ms : end_ms;
    do
    {
      int64_t remaining_ms = wake_ms - monotonic_ms();
      playback_event = poll(&playback, 1, remaining_ms > 0 ? (int)remaining_ms : 0);
    } while (playback_event < 0 && errno == EINTR);
  }

  if (playback_event < 0)
    perror("poll");
  printf("\e[?7h");
  fflush(stdout);

  int playback_status = pclose(player);
  if (playback_status < 0)
    perror("pclose");
  return playback_event < 0 || playback_status != 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
