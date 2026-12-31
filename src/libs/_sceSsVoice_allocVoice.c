#include "game/ref.h"

struct Level { unsigned char volume[4]; int addPitch; };
struct Param {
    int group, bank, sustain;
    int isNoise;
    int data, size;
    unsigned char noise;
    int rate, pitch;
    int leftVolume;
    unsigned char leftPan;
    int rightVolume;
    unsigned char rightPan;
    int adsr1, adsr2;
    signed char fineTune;
    unsigned char rootKey;
    signed char rootFine;
    unsigned char f3F, f40;
    int exclusive;
    unsigned priority;
    unsigned char channel, note;
    struct Level level;
};
struct Voice {
    unsigned char index;
    signed char state;
    int height;
    unsigned char volume[4];
    int addPitch;
    struct Param param;
};

extern int D_08A2C494;
extern int D_08AF4EC0;
extern struct Voice D_08AF4ED4[];
extern REF(struct Voice) D_08AF5CF8[];
extern REF(struct Voice) D_08AF5C78[];
extern REF(struct Voice) D_08AF5D78[];
extern int D_08AF4EC8, D_08AF4ECC, D_08AF4ED0;
extern unsigned D_08AF5BD4;
extern unsigned sceSasGetEndFlag(void);
extern void func_0899E288(struct Voice *);
extern int func_0899E7B0(REF(struct Voice) *, int, unsigned, unsigned);

int _sceSsVoice_allocVoice(unsigned priority, unsigned paused)
{
  unsigned ended;
  unsigned bit;
  int i;
  if (D_08A2C494 == -1)
    return 0x80450001;
  ended = sceSasGetEndFlag();
  ended &= ~paused;
  for (i = 0, bit = 1; i < D_08AF4EC0; i++)
  {
    if (D_08AF4ED4[i].state != 0 && (ended & ~D_08AF5BD4 & bit))
    {
      func_0899E288(&D_08AF4ED4[i]);
      return i;
    }
    bit <<= 1;
  }
  if (D_08AF4ECC != 0)
  {
    i = func_0899E7B0(D_08AF5CF8, D_08AF4ECC, priority, paused);
    if (i != -1)
      return i;
  }
  if (D_08AF4ED0 != 0)
  {
    i = func_0899E7B0(D_08AF5D78, D_08AF4ED0, priority, paused);
    if (i != -1)
      return i;
  }
  if (D_08AF4EC8 != 0)
  {
    i = func_0899E7B0(D_08AF5C78, D_08AF4EC8, priority, paused);
    if (i != -1)
      return i;
  }
  return 0x80450010;
}
