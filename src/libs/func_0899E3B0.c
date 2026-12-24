struct Level
{
  unsigned char volume[4];
  int addPitch;
};
struct Param
{
  int group;
  int bank;
  int sustain;
  int isNoise;
  int data;
  int size;
  unsigned char noise;
  int rate;
  int pitch;
  int leftVolume;
  unsigned char leftPan;
  int rightVolume;
  unsigned char rightPan;
  int adsr1;
  int adsr2;
  signed char fineTune;
  unsigned char rootKey;
  signed char rootFine;
  unsigned char f3F;
  unsigned char f40;
  int exclusive;
  unsigned priority;
  unsigned char channel;
  unsigned char note;
  struct Level level;
};
struct Voice
{
  unsigned char index;
  signed char state;
  int height;
  unsigned char volume[4];
  int addPitch;
  struct Param param;
};
extern int D_08A2C494;
extern unsigned D_08AF4EC0;
extern struct Voice D_08AF4ED4[];
extern int func_0899E828(int, int, int, int, int *, int *);
extern int sceSasSetVoice(int, int, int, int);
extern int sceSasSetNoise(int, int);
extern int sceSasSetPitch(int, int);
extern int sceSasSetVolume(int, int, int, int, int);
extern int sceSasSetSimpleADSR(int, int, int);
extern int sceSasSetKeyOn(int);
extern void func_0899B524(int, int, int, int, int);
extern unsigned short sceSsNote2Pitch(unsigned short, short, unsigned short, short);
struct Tuning
{
  char pad00[12];
  signed char fineTune;
  unsigned char rootKey;
  signed char rootFine;
};
int func_0899E3B0(struct Voice *voice)
{
  int volume[4];
  unsigned index;
  int pitch;
  struct Voice *v;
  int *output;
  struct Tuning *tuning;
  if (voice->param.isNoise == 0)
  {
    sceSasSetVoice(voice->index, voice->param.data, voice->param.size, 1);
  }
  else
  {
    sceSasSetNoise(voice->index, voice->param.noise);
  }
  output = &volume[0];
  index = voice->index;
  v = &D_08AF4ED4[index];
  if (v->param.note != 0xFF)
  {
    tuning = (struct Tuning *) (((char *) v) + 0x40);
    pitch = ((v->param.rate * sceSsNote2Pitch(tuning->rootKey, (tuning->rootFine * 127) / 100, v->param.note, (tuning->fineTune * 127) / 100)) / 44100u) + v->param.level.addPitch;
    pitch = (pitch > 0x4000) ? (0x4000) : (pitch);
    pitch = (pitch < 1) ? (1) : (pitch);
    sceSasSetPitch(voice->index, pitch);
  }
  else
  {
    sceSasSetPitch(index, voice->param.pitch);
  }
  D_08AF4ED4[index].addPitch = D_08AF4ED4[index].param.level.addPitch;
  func_0899E828(voice->param.leftVolume, voice->param.level.volume[0], voice->param.leftPan, voice->param.level.volume[1], output, &volume[1]);
  func_0899E828(voice->param.rightVolume, voice->param.level.volume[2], voice->param.rightPan, voice->param.level.volume[3], &volume[2], &volume[3]);
  sceSasSetVolume(voice->index, volume[0], volume[1], volume[2], volume[3]);
  sceSasSetSimpleADSR(voice->index, voice->param.adsr1, voice->param.adsr2);
  func_0899B524(voice->index, volume[0], volume[1], volume[2], volume[3]);
  voice->volume[0] = voice->param.level.volume[0];
  voice->volume[1] = voice->param.level.volume[1];
  voice->volume[2] = voice->param.level.volume[2];
  voice->volume[3] = voice->param.level.volume[3];
  return (sceSasSetKeyOn(voice->index) < 0) ? (-1) : (0);
}
