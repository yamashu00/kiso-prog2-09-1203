// kadai.cから複製したspla.cを、magnetic.cに変更。
// ILLIT「Magnetic」：Sharlee Music編曲のヴィオラ譜、冒頭8小節の抜粋。
// 出典：https://sharleemusic.com/wp-content/uploads/2024/06/magnetic_illit_viola.pdf
// 参照PDF：../output/pdf/illit-magnetic-viola.pdf
// 実行：cd kadai && gcc magnetic.c -o magnetic && ./magnetic
// WAVのみ生成：./magnetic --wav-only
// サムネイル：magnetic_thumbnail.png（内蔵image_genで生成）
// 生成指定：ピンクと紫の磁石、ハート、淡い青、Magnetic / ILLIT / MML COVER。
// AI使用：楽譜のMML化、オリジナル伴奏の編曲・音源合成、Cの編集、画像生成。
// 主旋律は参照譜の抜粋。和音・ベース・ドラムは独自に付けた伴奏。
#include <unistd.h>
#include <math.h>
#include "../mml/mml_lib.h"

#define FRAMES 2        // 絵の枚数
#define LOOPS  66       // 何コマ表示するか
#define SPEED  229008   // T131の8分音符（約0.229秒）。64コマで8小節。

#define _ 189
#define K 233
#define G 219
#define W 231
#define D 141
// _ 背景（薄紫）　K 黒　G ピンク　W 白　D 紫

// ヘッドホンを付けたオリジナルのインクしずく。2枚目でまばたき。
unsigned char dot[FRAMES][16][16] = {
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,G,G,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,G,G,G,G,_,_,_,_,_,_},
    {_,_,_,_,_,G,G,G,G,G,G,_,_,_,_,_},
    {_,_,_,_,G,G,G,G,G,G,G,G,_,_,_,_},
    {_,_,_,G,G,G,G,G,G,G,G,G,G,_,_,_},
    {_,_,K,K,G,G,G,G,G,G,G,G,K,K,_,_},
    {_,_,K,G,G,W,W,G,G,W,W,G,G,K,_,_},
    {_,_,K,G,G,W,K,G,G,W,K,G,G,K,_,_},
    {_,_,K,G,G,G,G,G,G,G,G,G,G,K,_,_},
    {_,_,K,K,G,G,G,K,K,G,G,G,K,K,_,_},
    {_,_,_,_,G,G,G,G,G,G,G,G,_,_,_,_},
    {_,_,_,_,_,G,G,G,G,G,G,_,_,_,_,_},
    {_,_,_,_,G,G,_,_,_,_,G,G,_,_,_,_},
    {_,_,_,D,D,D,_,_,_,_,D,D,D,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
  },
  {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,_,G,G,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,G,G,G,G,_,_,_,_,_,_},
    {_,_,_,_,_,G,G,G,G,G,G,_,_,_,_,_},
    {_,_,_,_,G,G,G,G,G,G,G,G,_,_,_,_},
    {_,_,_,G,G,G,G,G,G,G,G,G,G,_,_,_},
    {_,_,K,K,G,G,G,G,G,G,G,G,K,K,_,_},
    {_,_,K,G,G,G,G,G,G,G,G,G,G,K,_,_},
    {_,_,K,G,G,K,K,G,G,K,K,G,G,K,_,_},
    {_,_,K,G,G,G,G,G,G,G,G,G,G,K,_,_},
    {_,_,K,K,G,G,G,K,K,G,G,G,K,K,_,_},
    {_,_,_,_,G,G,G,G,G,G,G,G,_,_,_,_},
    {_,_,_,_,_,G,G,G,G,G,G,_,_,_,_,_},
    {_,_,_,_,_,G,G,_,_,G,G,_,_,_,_,_},
    {_,_,_,_,D,D,D,_,_,D,D,D,_,_,_,_},
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
  },
};


// 全パートをメモリ上でミックスし、1つのステレオWAVにする。
// 別々のafplayを起動しないので、パート間の再生開始がずれない。
#define BPM 131.0
#define BEAT (60.0 / BPM)
#define MUSIC_SECONDS (32.0 * BEAT)
#define TAIL_SECONDS 0.45

enum Instrument { LEAD, KEYS, BASS, PLUCK };

typedef struct {
  double *left;
  double *right;
  size_t frames;
} Mix;

static void add_sample(Mix *mix, size_t i, double value, double pan)
{
  if (i >= mix->frames) return;
  mix->left[i] += value * sqrt((1.0 - pan) * 0.5);
  mix->right[i] += value * sqrt((1.0 + pan) * 0.5);
}

static double noise_sample(uint32_t *state)
{
  *state = *state * 1664525u + 1013904223u;
  return ((*state >> 8) / 8388607.5) - 1.0;
}

static void add_note(Mix *mix, double start, double duration, double frequency,
                     int instrument, double gain, double pan)
{
  double release = instrument == KEYS ? 0.16 : 0.065;
  size_t begin = (size_t)(start * SR);
  size_t count = (size_t)((duration + release) * SR);
  for (size_t j = 0; j < count && begin + j < mix->frames; j++) {
    double t = (double)j / SR;
    double attack = fmin(t / 0.008, 1.0);
    double envelope = attack;
    if (t > duration) envelope *= fmax(0.0, 1.0 - (t - duration) / release);
    double phase = 2.0 * PI * frequency * t;
    double tone;
    if (instrument == LEAD) {
      // 丸いシンセ音。わずかなビブラートと倍音で輪郭を付ける。
      phase += 0.018 * sin(2.0 * PI * 5.2 * t);
      tone = (sin(phase) + 0.22 * sin(2 * phase) + 0.07 * sin(3 * phase)) / 1.29;
      envelope *= 0.76 + 0.24 * exp(-t * 10.0);
    } else if (instrument == KEYS) {
      // エレピ風：基音と、早く消えるベル状の倍音。
      tone = (sin(phase) + 0.32 * exp(-t * 8) * sin(3 * phase)
              + 0.12 * exp(-t * 14) * sin(7 * phase)) / 1.44;
      envelope *= exp(-t * 2.3);
    } else if (instrument == BASS) {
      tone = (sin(phase) + 0.28 * sin(2 * phase)) / 1.28;
      envelope *= exp(-t * 2.0);
    } else {
      tone = (sin(phase) + 0.22 * sin(2 * phase)) / 1.22;
      envelope *= exp(-t * 15.0);
    }
    // キックの直後だけ伴奏を下げ、低音とリズムを聞き取りやすくする。
    double duck = instrument == LEAD ? 1.0 :
      0.60 + 0.40 * (1.0 - exp(-fmod(start + t, BEAT) * 22.0));
    double value = tone * envelope * gain * duck;
    add_sample(mix, begin + j, value, pan);
    if (instrument == LEAD) {
      // 付点8分ディレイを反対側へ。末尾の余韻も同じバッファに収める。
      add_sample(mix, begin + j + (size_t)(BEAT * 0.75 * SR), value * 0.16, -0.65);
      add_sample(mix, begin + j + (size_t)(BEAT * 1.5 * SR), value * 0.06, 0.65);
    }
  }
}

// この作品で使うMML（音符・休符・T/O/L/Q/V/@・半音・付点）を合成する。
// 時間は浮動小数で累積し、パートごとのサンプル丸め誤差を防ぐ。
static double add_mml(Mix *mix, const char *score, int instrument, double gain, double pan)
{
  int octave = 4, length = 8, gate = 7;
  double tempo = BPM, volume = 1.0, cursor = 0.0;
  const char *p = score;
  while (*p) {
    char c = UC(*p);
    if (strchr("TOLQV@", c)) {
      p++;
      double number = read_number(&p);
      if (number < 0) continue;
      if (c == 'T' && number > 0) tempo = number;
      if (c == 'O') octave = (int)number;
      if (c == 'L' && number > 0) length = (int)number;
      if (c == 'Q') gate = (int)number;
      if (c == 'V') volume = number / 4.0;
      // @は元の教材との互換用。音色はinstrumentで指定する。
      continue;
    }
    if (c == '>') { octave++; p++; continue; }
    if (c == '<') { octave--; p++; continue; }
    int note = note_index_from_char(c);
    if (note < 0 && c != 'R') { p++; continue; }
    p++;
    if (c != 'R') {
      if (*p == '+' || *p == '#') { note++; p++; }
      else if (*p == '-') { note--; p++; }
    }
    double number = read_number(&p);
    double duration = 240.0 / tempo / (number > 0 ? number : length);
    double extra = duration * 0.5;
    while (*p == '.') { duration += extra; extra *= 0.5; p++; }
    if (c != 'R') {
      double frequency = note_freq(octave, note, 440.0);
      add_note(mix, cursor, duration * gate / 8.0, frequency,
               instrument, gain * volume, pan);
    }
    cursor += duration;
  }
  return cursor;
}

static void add_drums(Mix *mix)
{
  uint32_t random_state = 131;
  for (int step = 0; step < 64; step++) {
    size_t begin = (size_t)(step * BEAT * 0.5 * SR);
    // ハイハット：短い高域ノイズ。裏拍を少し強く、左右へ振る。
    double previous = 0;
    for (size_t j = 0; j < (size_t)(0.055 * SR); j++) {
      double t = (double)j / SR;
      double noise = noise_sample(&random_state);
      double high = (noise - previous) * 0.5;
      previous = noise;
      add_sample(mix, begin + j, high * exp(-t * 90) *
                 (step % 2 ? 0.075 : 0.045), step % 2 ? 0.50 : -0.35);
    }
    if (step % 2 == 0) {
      // 4つ打ちキック：急に下がる音程と短いアタック音。
      for (size_t j = 0; j < (size_t)(0.21 * SR); j++) {
        double t = (double)j / SR;
        double phase = 2 * PI * (48 * t + 95 * 0.018 * (1 - exp(-t / 0.018)));
        double value = sin(phase) * exp(-t * 21) * fmin(t / 0.002, 1.0);
        value += noise_sample(&random_state) * exp(-t * 500) * 0.10;
        add_sample(mix, begin + j, value * 0.48, 0);
      }
    }
    if (step % 4 == 2) {
      // 2拍目・4拍目のスネア／クラップ。
      for (size_t j = 0; j < (size_t)(0.14 * SR); j++) {
        double t = (double)j / SR;
        double noise = noise_sample(&random_state);
        double body = sin(2 * PI * 185 * t) * exp(-t * 38);
        double clap = noise * exp(-t * 32) * (0.55 + 0.45 * fabs(sin(2 * PI * 70 * t)));
        add_sample(mix, begin + j, (body * 0.07 + clap * 0.20) * fmin(t / 0.001, 1.0), 0.1);
      }
    }
  }
}

static void write_stereo_wav(Mix *mix, const char *path)
{
  size_t count = mix->frames * 2;
  int16_t *pcm = calloc(count, sizeof(*pcm));
  if (!pcm) { fprintf(stderr, "Not enough memory for WAV.\n"); exit(1); }
  double peak = 0;
  // 先頭と末尾をフェードし、クリック音と余韻の急な切断を防ぐ。
  for (size_t i = 0; i < mix->frames; i++) {
    double fade = fmin(1.0, (double)i / (SR * 0.005));
    fade *= fmin(1.0, (double)(mix->frames - 1 - i) / (SR * 0.12));
    mix->left[i] *= fade;
    mix->right[i] *= fade;
    peak = fmax(peak, fmax(fabs(mix->left[i]), fabs(mix->right[i])));
  }
  double level = peak > 0 ? 0.86 / peak : 1;
  for (size_t i = 0; i < mix->frames; i++) {
    pcm[i * 2] = (int16_t)lrint(mix->left[i] * level * 32767);
    pcm[i * 2 + 1] = (int16_t)lrint(mix->right[i] * level * 32767);
  }
  FILE *fp = fopen(path, "wb");
  if (!fp) { perror(path); free(pcm); exit(1); }
  uint32_t bytes = (uint32_t)(count * sizeof(*pcm));
  uint32_t size = 36 + bytes, format_size = 16, sample_rate = SR, byte_rate = SR * 4;
  uint16_t format = 1, channels = 2, alignment = 4, bits = 16;
  int ok = fwrite("RIFF", 1, 4, fp) == 4;
  ok &= fwrite(&size, 4, 1, fp) == 1;
  ok &= fwrite("WAVEfmt ", 1, 8, fp) == 8;
  ok &= fwrite(&format_size, 4, 1, fp) == 1;
  ok &= fwrite(&format, 2, 1, fp) == 1;
  ok &= fwrite(&channels, 2, 1, fp) == 1;
  ok &= fwrite(&sample_rate, 4, 1, fp) == 1;
  ok &= fwrite(&byte_rate, 4, 1, fp) == 1;
  ok &= fwrite(&alignment, 2, 1, fp) == 1;
  ok &= fwrite(&bits, 2, 1, fp) == 1;
  ok &= fwrite("data", 1, 4, fp) == 4;
  ok &= fwrite(&bytes, 4, 1, fp) == 1;
  ok &= fwrite(pcm, sizeof(*pcm), count, fp) == count;
  if (fclose(fp) != 0) ok = 0;
  free(pcm);
  if (!ok) { fprintf(stderr, "WAV write failed: %s\n", path); exit(1); }
}

static void arrange_song(const char *melody)
{
  Mix mix = {0};
  mix.frames = (size_t)((MUSIC_SECONDS + TAIL_SECONDS) * SR);
  mix.left = calloc(mix.frames, sizeof(double));
  mix.right = calloc(mix.frames, sizeof(double));
  if (!mix.left || !mix.right) {
    free(mix.left); free(mix.right);
    fprintf(stderr, "Not enough memory for mixing.\n"); exit(1);
  }
  double melody_duration = add_mml(&mix, melody, LEAD, 0.33, 0.05);
  if (fabs(melody_duration - MUSIC_SECONDS) > 0.001) {
    fprintf(stderr, "Melody must have 8 bars.\n"); exit(1);
  }
  // Gbmaj7 - Fm7 - Bbm7 - Dbmaj7。原曲の伴奏を採譜したものではなく独自編曲。
  const int chords[4][4] = {
    {54, 58, 61, 65}, {53, 56, 60, 63},
    {58, 61, 65, 68}, {61, 65, 68, 72}
  }; // MIDI番号（C4=60）
  const int roots[4] = {42, 41, 46, 49};
  for (int bar = 0; bar < 8; bar++) {
    int chord = bar % 4;
    double start = bar * BEAT * 4;
    for (int hit = 0; hit < 3; hit++) {
      const double timing[3] = {0, 1.5, 3};
      for (int voice = 0; voice < 4; voice++) {
        int midi = chords[chord][voice];
        add_note(&mix, start + timing[hit] * BEAT, BEAT * 0.65,
                 note_freq(midi / 12 - 1, midi % 12, 440), KEYS,
                 0.10, -0.60 + voice * 0.40);
      }
    }
    for (int beat = 0; beat < 4; beat++) {
      int midi = roots[chord] + (beat == 3 ? 12 : 0);
      add_note(&mix, start + beat * BEAT, BEAT * 0.55,
               note_freq(midi / 12 - 1, midi % 12, 440), BASS, 0.26, 0);
    }
    // 後半で高いプラックを足して展開を付ける。
    if (bar >= 4) {
      for (int step = 0; step < 8; step++) {
        int midi = chords[chord][step % 4] + 12;
        add_note(&mix, start + step * BEAT * 0.5, BEAT * 0.25,
                 note_freq(midi / 12 - 1, midi % 12, 440), PLUCK,
                 0.045, step % 2 ? 0.70 : -0.70);
      }
    }
  }
  add_drums(&mix);
  write_stereo_wav(&mix, "magnetic.wav");
  free(mix.left);
  free(mix.right);
}

int main(int argc, char **argv)
{
  // ① 楽譜の冒頭8小節に伴奏を付けた、約15秒の抜粋。
  // ハ音記号（中央の線がC4）、変ロ・変ホ・変イ・変ニ・変トを反映。
  // 楽譜にテンポ指定がないため、再生テンポは131 BPMに設定。
  // 主旋律MMLを、下のarrange_songでシンセ・エレピ・ベース・ドラムに合成。
  const char theme[] =
    "T131 @4 Q7 V4 O4 L8 "
    "A- F F F R A- F A- "             // 1: ラ♭ ファ ファ ファ 休 ラ♭ ファ ラ♭
    "E-4 R A- F A- F E- "             // 2
    "A- R F R R A- F A- "             // 3
    "E- R R A- G- F G- A- "           // 4
    "A- R R4 A- R R4 "                // 5
    "A- R R A- >F4 <A- A- "           // 6
    "A- R R4 A- R R4 "                // 7
    "A- R R A- G- F E- D- ";          // 8
  arrange_song(theme);
  // 音を鳴らさずWAVだけ作る場合：./magnetic --wav-only
  if (argc > 1 && strcmp(argv[1], "--wav-only") == 0) return 0;
  if (system("afplay magnetic.wav &") == -1) {
    perror("afplay");
    return 1;
  }

  // ② キャラのアニメを表示する
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  for (int k = 0; k < LOOPS; k++) {
    printf("\e[H\e[J\e[?7l");   // 画面消去
    printf("ILLIT - Magnetic / 8-bar arrangement / synth + keys + bass + drums\n");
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
  printf("\033[?7h\033[0m");  // 端末の自動折り返しを戻す
  fflush(stdout);
  return 0;
}
