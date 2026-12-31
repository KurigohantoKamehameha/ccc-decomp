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
extern unsigned D_08AF4EC0;
extern struct Voice D_08AF4ED4[];
extern REF(struct Voice) D_08AF5CF8[];
extern REF(struct Voice) D_08AF5C78[];
extern REF(struct Voice) D_08AF5D78[];
extern unsigned D_08AF4EC8, D_08AF4ECC, D_08AF4ED0;
extern unsigned D_08AF5BD4;
extern int D_08AF5BD8[];
extern struct Voice *func_0899E318(unsigned *, REF(struct Voice) *, unsigned *, REF(struct Voice) *, int);
extern int sceSasSetKeyOff(int);
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
extern int func_0899E3B0(struct Voice *);

int _sceSsVoice_noteOn(unsigned index, int paused, struct Param *param)
{
  struct Voice *voice;
  if (D_08A2C494 == -1)
    return 0x80450001;
  if (index >= D_08AF4EC0)
    return 0x80450011;
  if (D_08AF4ED4[index].state == 0)
    return 0x80450012;
  if (paused != 0)
    return 0x80450013;
  switch (D_08AF4ED4[index].state)
  {
  case 3:
    voice = func_0899E318(&D_08AF4EC8, D_08AF5C78, &D_08AF4EC8, D_08AF5C78, index);
    voice->param = *param;
    sceSasSetKeyOff(voice->index);
    func_0899E3B0(voice);
    break;
  case 5:
    voice = func_0899E318(&D_08AF4ECC, D_08AF5CF8, &D_08AF4EC8, D_08AF5C78, index);
    voice->state = 3;
    voice->param = *param;
    func_0899E3B0(voice);
    break;
  case 7:
    voice = func_0899E318(&D_08AF4ED0, D_08AF5D78, &D_08AF4EC8, D_08AF5C78, index);
    voice->state = 3;
    voice->param = *param;
    sceSasSetKeyOff(voice->index);
    func_0899E3B0(voice);
    break;
  }
  sceKernelLockLwMutex(D_08AF5BD8, 1, 0);
  D_08AF5BD4 |= 1 << index;
  sceKernelUnlockLwMutex(D_08AF5BD8, 1);
  return 0;
}
