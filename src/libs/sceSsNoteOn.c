#include "game/ref.h"
#include "game/addr.h"

extern int D_08A2C490;
extern int D_08AF4A7C[];
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
struct Sound { REF(void) header; int size; };
struct Program { unsigned count; char pad04[0xC]; int tones[1]; };
struct Tone { char pad00[0x10]; unsigned keyLow, keyHigh; };
extern REF(struct Sound) D_08AF4878[0x80];
extern int func_0899C2AC(void *, int, REF(struct Program) *);
extern int _sceSsSdphd_getToneParam(void *, int, struct Tone **);
extern int func_0899BADC(int, int, int, unsigned, int, int, int, Addr);

unsigned sceSsNoteOn(int bank, int channel, int programIndex, unsigned key, int velocity, int pan, int group)
{
  REF(struct Program) program;
  struct Tone *tone;
  unsigned mask = 0;
  int voice;
  unsigned i;
  if (D_08A2C490 == -1)
    return mask;
  if ((unsigned)bank >= 0x80)
    return mask;
  if (D_08AF4878[bank] == 0)
    return mask;
  sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
  if (func_0899C2AC(D_08AF4878[bank]->header, programIndex, &program) != 0)
    goto end;
    for (i = 0; i < program->count; i++)
    {
      if (_sceSsSdphd_getToneParam(D_08AF4878[bank]->header, program->tones[i], &tone) >= 0 && tone->keyLow <= key && key <= tone->keyHigh)
      {
        voice = func_0899BADC(bank, program->tones[i], channel, key, 0, velocity, group, pan);
        if (voice >= 0)
          mask |= 1 << voice;
      }
    }
end:
  sceKernelUnlockLwMutex(D_08AF4A7C, 1);
  return mask;
}
