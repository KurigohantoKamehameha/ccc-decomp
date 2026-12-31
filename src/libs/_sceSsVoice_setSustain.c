#include "game/ref.h"
#include "game/unsized.h"
struct Voice
{
  unsigned char index;
  signed char state;
  char pad02[2];
  int height;
  char pad08[8];
  int f10;
  int f14;
  int sustain;
  char pad1C[0x38];
  int group;
  char pad58[4];
  unsigned char status;
  unsigned char note;
  char pad5E[10];
};
extern int D_08A2C494;
extern unsigned D_08AF4EC0;
extern struct Voice D_08AF4ED4[];
extern REF(struct Voice) D_08AF5CF8[];
extern REF(struct Voice) D_08AF5C78[];
extern REF(struct Voice) D_08AF5D78[];
extern unsigned D_08AF4EC8;
extern unsigned D_08AF4ECC;
extern unsigned D_08AF4ED0;
extern unsigned D_08AF5BD4;
extern int D_08AF5BD8[UNSIZED];
extern struct Voice *func_0899E318(unsigned *, REF(struct Voice) *, unsigned *, REF(struct Voice) *, int);
extern int sceSasSetKeyOff(int);
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
int _sceSsVoice_setSustain(unsigned index, int paused, unsigned sustain)
{
  struct Voice *voice;
  struct Voice *released;
  if (D_08A2C494 == -1)
  {
    return 0x80450001;
  }
  if (index >= D_08AF4EC0)
  {
    return 0x80450011;
  }
  if (sustain > 1)
  {
    return 0x8045000A;
  }
  voice = &D_08AF4ED4[index];
  if (voice->state == 0)
  {
    return 0x80450012;
  }
  if (paused != 0)
  {
    return 0x80450013;
  }
  if (sustain == 0)
  {
    if (voice->state == 7)
    {
      released = func_0899E318(&D_08AF4ED0, D_08AF5D78, &D_08AF4ECC, D_08AF5CF8, index);
      released->state = 5;
      released->sustain = 0;
      sceSasSetKeyOff(released->index);
    }
    else
      if (voice->state == 3)
    {
      voice->sustain = 0;
    }
  }
  else
    if (voice->state == 3)
  {
    voice->sustain = sustain;
  }
  sceKernelLockLwMutex(D_08AF5BD8, 1, 0);
  D_08AF5BD4 |= 1 << index;
  sceKernelUnlockLwMutex(D_08AF5BD8, 1);
  return 0;
}
