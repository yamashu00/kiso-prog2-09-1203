// ヴェルディ：歌劇「アイーダ」より凱旋行進曲。約70秒の応援向けアレンジ。
// 原曲全体（約5分）の完全再現ではなく、有名な主題を中心にした32小節構成。
// 参照：H. R. Shelley編曲、G. Schirmer刊、1885年版（印刷5ページ）。
// https://urresearch.rochester.edu/institutionalPublicationPublicView.action?institutionalItemId=23147&versionNumber=1
// 保存楽譜：../output/pdf/aida-grand-march-1885.pdf
// 主題の音高・リズムは楽譜に基づく。前奏・間奏・終奏・伴奏は独自編曲。
// gcc aida.c -o aida && ./aida （Linuxではコンパイル時に -lm を追加）
// ./aida --wav-only で、音を鳴らさずaida.wavを生成。
// サムネイル：aida_thumbnail.png。内蔵image_genで生成。
// 生成指定：スタジアム、金色のトランペット、凱旋行進曲 / AIDA / BRASS & DRUMS。
// AI使用：採譜、編曲、C編集、オリジナルのドット絵・サムネイル生成。
#include <unistd.h>
#include <math.h>
#define SR 32000
#include "../mml/mml_lib.h"

#define FRAMES 2        // 絵の枚数
#define LOOPS  261      // 32小節＋余韻
#define SPEED  267857   // T112の8分音符（約0.268秒）

#define _ 17
#define K 233
#define G 220
#define W 231
#define D 27
// _ 背景（紺）　K 黒　G 金色　W 白　D 青

// 回転するサッカーボールのオリジナル16×16ドット絵（2コマ）。
unsigned char dot[FRAMES][16][16] = {
  {
    {_,_,_,_,_,_,_,W,K,_,_,_,_,_,_,_},
    {_,_,_,_,W,W,W,W,K,K,K,K,_,_,_,_},
    {_,_,_,K,W,W,W,W,K,K,K,K,W,_,_,_},
    {_,_,K,K,K,W,W,W,K,K,K,K,W,W,_,_},
    {_,K,K,K,K,W,W,W,W,W,W,W,W,W,W,_},
    {_,K,K,K,K,W,W,W,W,W,W,W,W,W,W,_},
    {_,W,W,W,W,W,K,K,K,K,W,W,W,K,K,_},
    {W,W,W,W,W,W,K,K,K,K,W,W,K,K,K,K},
    {W,W,W,W,W,W,K,K,K,K,W,W,K,K,K,K},
    {_,W,W,W,W,W,K,K,K,K,W,W,W,K,K,_},
    {_,K,K,K,K,W,W,W,W,W,W,W,W,W,W,_},
    {_,K,K,K,K,W,W,W,W,W,W,W,W,W,W,_},
    {_,_,K,K,K,W,W,W,K,K,K,K,W,W,_,_},
    {_,_,_,K,W,W,W,W,K,K,K,K,W,_,_,_},
    {_,_,_,_,W,W,W,W,K,K,K,K,_,_,_,_},
    {_,_,_,_,_,_,_,W,K,_,_,_,_,_,_,_},
  },
  {
    {_,_,_,_,_,_,_,W,W,_,_,_,_,_,_,_},
    {_,_,_,_,K,K,W,W,W,W,K,K,_,_,_,_},
    {_,_,_,K,K,K,W,W,W,K,K,K,K,_,_,_},
    {_,_,K,K,K,K,W,W,W,W,K,K,K,K,_,_},
    {_,W,W,K,K,K,W,W,W,W,K,K,K,W,W,_},
    {_,W,W,W,W,W,W,W,W,W,W,W,W,W,W,_},
    {_,W,W,W,W,W,K,K,K,K,W,W,W,W,W,_},
    {W,W,W,W,W,W,K,K,K,K,W,W,W,W,W,W},
    {K,K,K,K,W,W,K,K,K,K,W,W,K,K,K,K},
    {_,K,K,K,W,W,K,K,K,K,W,W,K,K,K,_},
    {_,K,K,K,W,W,W,W,W,W,W,W,K,K,K,_},
    {_,K,K,K,W,W,W,W,W,W,W,W,W,K,K,_},
    {_,_,W,W,W,W,W,K,K,W,W,W,W,W,_,_},
    {_,_,_,W,W,W,K,K,K,K,W,W,W,_,_,_},
    {_,_,_,_,W,W,K,K,K,K,W,W,_,_,_,_},
    {_,_,_,_,_,_,_,K,K,_,_,_,_,_,_,_},
  },
};

// 全パートをメモリ上でミックスし、1つのステレオWAVにする。
// 別々のafplayを起動しないので、パート間の再生開始がずれない。
#define BPM 112.0
#define BEAT (60.0 / BPM)
#define MUSIC_SECONDS (128.0 * BEAT)
#define TAIL_SECONDS 1.2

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
      // トランペット風：倍音の多い立ち上がりと、控えめなビブラート。
      phase += 0.022 * sin(2 * PI * 5.0 * t) * fmin(t * 5, 1.0);
      tone = (sin(phase) + 0.60*sin(2*phase) + 0.36*sin(3*phase)
              + 0.19*sin(4*phase) + 0.09*sin(5*phase)) / 2.24;
      envelope *= (0.83 + 0.17 * exp(-t * 9));
    } else if (instrument == KEYS) {
      // ホルン／低音金管風の柔らかい和音。
      tone = (sin(phase) + 0.28*sin(2*phase) + 0.14*sin(3*phase)) / 1.42;
      envelope *= 0.80 + 0.20 * exp(-t * 4);
    } else if (instrument == BASS) {
      tone = (sin(phase) + 0.28 * sin(2 * phase)) / 1.28;
      envelope *= exp(-t * 2.0);
    } else {
      tone = (sin(phase) + 0.22 * sin(2 * phase)) / 1.22;
      envelope *= exp(-t * 15.0);
    }
    double value = tone * envelope * gain;
    add_sample(mix, begin + j, value, pan);
    if (instrument == LEAD || instrument == KEYS) {
      // スタジアムらしい短い反響。3回の反射を左右へ広げる。
      add_sample(mix, begin+j+(size_t)(0.095*SR), value*0.10, -0.7);
      add_sample(mix, begin+j+(size_t)(0.173*SR), value*0.07, 0.7);
      add_sample(mix, begin+j+(size_t)(0.267*SR), value*0.035, -pan);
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

// 行進曲の大太鼓、スネア、節目のシンバル。
static void add_drums(Mix *mix)
{
  uint32_t random_state = 1871;
  for (int step = 0; step < 256; step++) {
    double start = step * BEAT * 0.5;
    size_t begin = (size_t)(start * SR);
    int bar = step / 8;
    // 終奏では最終和音を伸ばすため、最後の2小節は頭だけ。
    if (bar >= 30 && step % 8 != 0) continue;
    if (step % 4 == 0) {
      for (size_t j=0; j<(size_t)(0.30*SR); j++) {
        double t=(double)j/SR;
        double phase=2*PI*(52*t+35*0.025*(1-exp(-t/0.025)));
        double hit=sin(phase)*exp(-t*13)*fmin(t/0.003,1.0);
        add_sample(mix,begin+j,hit*0.36,0);
      }
    }
    // 表拍・裏拍の強弱と、各フレーズ末尾の16分ロール。
    int roll = (bar == 1 || bar == 13 || bar == 17 || bar == 29) && step % 8 >= 6;
    int hits = roll ? 2 : 1;
    for (int h=0; h<hits; h++) {
      size_t offset=begin+(size_t)(h*BEAT*0.25*SR);
      double gain=step%4==2 ? 0.16 : (step%2==0 ? 0.085 : 0.040);
      if (roll) gain=0.10+0.025*(step%8-6);
      for (size_t j=0; j<(size_t)(0.12*SR); j++) {
        double t=(double)j/SR;
        double body=sin(2*PI*175*t)*exp(-t*35);
        double noise=noise_sample(&random_state);
        double hit=(noise*0.8+body*0.2)*exp(-t*32)*fmin(t/0.001,1.0);
        add_sample(mix,offset+j,hit*gain,0.25);
      }
    }
    if (step%8==0 && (bar==2 || bar==18 || bar==30 || bar==31)) {
      double last=0;
      for (size_t j=0; j<(size_t)(0.75*SR); j++) {
        double t=(double)j/SR;
        double noise=noise_sample(&random_state);
        double cymbal=(noise-last)*0.5; last=noise;
        add_sample(mix,begin+j,cymbal*exp(-t*6)*0.15,-0.4);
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


// 1885年版の印刷5ページ目、トランペット主題を移したMML。
// 変ホ長調の調号に加え、主題内のレ♭を明記。12・24は三連符。
static const char theme[] =
  "O4 A-2. B-12 E-12 B-12 "
  "O5 C4 C4 C4 C12 D-12 <A-12 "
  "O5 C4. <B-8 A-4 R4 "
  "O4 B-8 >C8 C8. <B-16 A-8 R8 B-8. >C16 "
  "O5 C4 <B-8. >C16 C4 <A-8. B-16 "
  "O4 B-4. F24 F24 F24 F4 G4 "
  "O4 A-2. B-12 E-12 B-12 "
  "O5 C4 C4 C4 C12 D-12 <A-12 "
  "O5 C4. <B-8 A-4 R4 "
  "O4 B-8 >C8 C8. <B-16 A-8 R8 B-8. >C16 "
  "O5 C4 <B-8. >C16 C4 <B-12 >C12 <B-12 "
  "O4 A-2 R4 A-12 E-12 A-12 ";

static const char bridge[] =
  "O4 F4 A-4 >D-2 "
  "O5 C4 <A-4 F4 D-4 "
  "O4 E-4 G4 B-4 >D-4 "
  "O5 C8 <B-8 A-8 G8 F8 E-8 D-8 E-8 ";

static void arrange_song(void)
{
  Mix mix={0};
  mix.frames=(size_t)((MUSIC_SECONDS+TAIL_SECONDS)*SR);
  mix.left=calloc(mix.frames,sizeof(double));
  mix.right=calloc(mix.frames,sizeof(double));
  if (!mix.left || !mix.right) {
    free(mix.left); free(mix.right);
    fprintf(stderr,"Not enough memory for mixing.\n"); exit(1);
  }
  // MMLを1本に連結：前奏2＋主題12＋間奏4＋主題12＋終奏2＝32小節。
  char score[4096];
  int length=snprintf(score,sizeof(score),
    "T112 Q7 V4 L4 R1 R1 %s %s %s O4 A-1 A-1",theme,bridge,theme);
  if (length<0 || (size_t)length>=sizeof(score)) {
    fprintf(stderr,"Score buffer too short.\n"); exit(1);
  }
  double duration=add_mml(&mix,score,LEAD,0.34,0.05);
  if (fabs(duration-MUSIC_SECONDS)>0.001) {
    fprintf(stderr,"Expected 128 beats, got %.6f.\n",duration/BEAT); exit(1);
  }
  // 原曲主題への独自伴奏。Ab / Db / Eb7 / Fm の4種類。
  const int chords[4][4]={{56,60,63,68},{53,56,61,65},{55,58,61,63},{53,56,60,65}};
  const int roots[4]={44,37,39,41};
  const int harmony[12]={0,0,1,2,0,2,0,0,1,2,0,0};
  for (int bar=0; bar<32; bar++) {
    int chord=0;
    if (bar>=2 && bar<14) chord=harmony[bar-2];
    else if (bar>=14 && bar<18) {
      const int passage[4]={1,3,2,2}; chord=passage[bar-14];
    } else if (bar>=18 && bar<30) chord=harmony[bar-18];
    double start=bar*4*BEAT;
    double gain=bar<2 ? 0.045 : (bar>=18 ? 0.095 : 0.073);
    int hits=bar>=30 ? 1 : 2;
    for (int hit=0; hit<hits; hit++) {
      double sustain=bar>=30 ? 3.7*BEAT : 1.65*BEAT;
      for (int voice=0; voice<4; voice++) {
        int midi=chords[chord][voice];
        add_note(&mix,start+hit*2*BEAT,sustain,
          note_freq(midi/12-1,midi%12,440),KEYS,gain,-0.65+voice*0.4);
      }
    }
    for (int beat=0; beat<4; beat++) {
      if (bar>=30 && beat!=0) continue;
      int midi=roots[chord]+(beat%2 ? 7 : 0);
      add_note(&mix,start+beat*BEAT,BEAT*(bar>=30?3.7:0.72),
        note_freq(midi/12-1,midi%12,440),BASS,0.24,0);
    }
  }
  // 2回目の主題は1オクターブ下のトランペットを重ねて厚くする。
  // MML内のO4/O5をそれぞれO3/O4へ変更し、休符で18小節待つ。
  char lower[2048]="T112 Q6 V4 L4 ";
  size_t used=strlen(lower);
  for (int bar=0; bar<18; bar++) {
    memcpy(lower+used,"R1 ",3); used+=3;
  }
  for (const char *p=theme; *p; p++) {
    lower[used++]=*p;
    if (*p=='O' && p[1]>='1' && p[1]<='9') lower[used++]=*++p-1;
  }
  lower[used]=0;
  add_mml(&mix,lower,LEAD,0.11,-0.3);
  add_drums(&mix);
  write_stereo_wav(&mix,"aida.wav");
  free(mix.left); free(mix.right);
}

int main(int argc,char **argv)
{
  arrange_song();
  if (argc>1 && strcmp(argv[1],"--wav-only")==0) {
    puts("Created aida.wav (32-bar stadium arrangement, about 70 seconds).");
    return 0;
  }
  if (system("afplay aida.wav &")==-1) { perror("afplay"); return 1; }
  static char buf[1<<15];
  setvbuf(stdout,buf,_IOFBF,sizeof(buf));
  for (int frame=0; frame<LOOPS; frame++) {
    double seconds=frame*SPEED/1000000.0;
    int bar=(int)(seconds/BEAT/4);
    const char *section=bar<2?"INTRO":bar<14?"MAIN THEME":bar<18?"INTERLUDE":bar<30?"GRAND REPRISE":"FINALE";
    printf("\033[H\033[J\033[?7l");
    printf("AIDA - Triumphal March / Verdi\n");
    printf("BRASS + HORNS + BASS + MARCHING DRUMS\n");
    printf("%s  %02d/32  %05.1fs\n",section,bar<32?bar+1:32,seconds);
    for (int y=0; y<16; y++) {
      for (int x=0; x<16; x++)
        printf("\033[48;5;%dm  \033[0m",dot[frame%FRAMES][y][x]);
      putchar('\n');
    }
    fflush(stdout);
    usleep(SPEED);
  }
  printf("\033[?7h\033[0m"); fflush(stdout);
  return 0;
}
