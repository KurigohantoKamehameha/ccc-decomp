#include "game/ref.h"
#include "game/addr.h"

struct Tone
{
  int wave;
  unsigned priority;
  int exclusive;
  int noise;
  unsigned keyLow;
  unsigned keyHigh;
  char pad18[8];
  int leftVolume;
  int leftPan;
  int rightVolume;
  int rightPan;
  int rootKey;
  int rootFine;
  int fineTune;
  int f3C;
  int f40;
  int f44;
  char pad48[8];
  int adsr1;
  int adsr2;
};
struct Wave
{
  int offset;
  int rate;
  int size;
};
struct Sound
{
  REF(void) header;
  int data;
};
struct Source
{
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
  unsigned char fineTune;
  unsigned char rootKey;
  unsigned char rootFine;
  unsigned char f33;
  unsigned char f34;
  int exclusive;
  unsigned priority;
};
extern REF(struct Sound) D_08AF4878[0x80];
extern int _sceSsSdphd_getToneParam(void *, int, struct Tone **);
extern int func_0899C18C(void *, int, struct Wave **);
Addr func_0899BF44(int bank, int index, struct Source *source)
{
  struct Tone *tone;
  struct Wave *wave;
  int data;
  if (_sceSsSdphd_getToneParam(D_08AF4878[bank]->header, index, &tone) < 0)
  {
    return 0x80450005;
  }
  if (tone->wave == (-1))
  {
    source->isNoise = 1;
    source->noise = tone->noise;
  }
  else
  {
    if (func_0899C18C(D_08AF4878[bank]->header, tone->wave, &wave) < 0)
    {
      return 0x80450005;
    }
    source->isNoise = 0;
    data = D_08AF4878[bank]->data + wave->offset;
    source->size = wave->size;
    source->rate = wave->rate;
    source->data = data;
  }
  source->leftVolume = tone->leftVolume;
  source->leftPan = tone->leftPan;
  source->rightVolume = tone->rightVolume;
  source->rightPan = tone->rightPan;
  source->adsr1 = tone->adsr1;
  source->adsr2 = tone->adsr2;
  source->fineTune = tone->fineTune;
  source->rootKey = tone->rootKey;
  source->rootFine = tone->rootFine;
  source->exclusive = tone->exclusive;
  source->priority = tone->priority;
  source->f33 = tone->f40;
  source->f34 = tone->f44;
  return 0;
}
