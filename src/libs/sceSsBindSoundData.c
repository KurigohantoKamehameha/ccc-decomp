#include "game/ref.h"
#include "game/addr.h"

struct Sound { REF(void) data; REF(void) size; };
struct Track { int f0, f4, f8, fC; };
extern int D_08A2C490;
extern REF(struct Sound) D_08AF4878[0x80];
extern struct Track D_08AF4A9C[32];

int sceSsBindSoundData(struct Sound *sound, void *data, void *size)
{
  unsigned i;
  int j;
  if (D_08A2C490 == -1)
    return 0x80450001;
  if (sound == 0 || data == 0 || size == 0)
    return 0x8045000A;
  for (i = 0; i < 0x80; i++)
  {
    if (D_08AF4878[i] == 0)
    {
      sound->size = size;
      D_08AF4878[i] = sound;
      sound->data = data;
      return i;
    }
  }

  for (j = 0; j < 32; j++)
  {
    D_08AF4A9C[j].f4 = 0;
    D_08AF4A9C[j].f0 = 0;
    D_08AF4A9C[j].fC = 0;
    D_08AF4A9C[j].f8 = 0;
  }

  return 0x8045000F;
}
