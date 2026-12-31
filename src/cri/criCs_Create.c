#include "game/addr.h"

struct Mutex
{
  int f0;
  int f4;
  char mutex[4];
};
extern const char D_08A24E1C[];
extern const char D_08A24E28[];
extern const char D_08A24E60[];
extern void func_089874E0(void);
extern int func_08984A78(int, const char *, int);
extern void func_08984668(void *, int);
extern int func_089848EC(int, const char *);
extern int sceKernelCreateLwMutex(void *, const char *, int, int, void *);
struct Mutex *criCs_Create(void *work, unsigned size)
{
  struct Mutex *cs = (struct Mutex *) (((((UAddr) work) + 7) / 8) * 8);
  size = size;
  func_089874E0();
  if (size < 0x30)
  {
    func_08984A78(0, D_08A24E60, -3);
    return 0;
  }
  func_08984668(work, size);
  ((struct Mutex *) (((((UAddr) work) + 7) / 8) * 8))->f0 = 0;
  ((struct Mutex *) (((((UAddr) work) + 7) / 8) * 8))->f4 = 0;
  if (sceKernelCreateLwMutex(((struct Mutex *) (((((UAddr) work) + 7) / 8) * 8))->mutex, D_08A24E1C, 0x100, 0, 0) < 0)
  {
    func_089848EC(0, D_08A24E28);
    return 0;
  }
  return (struct Mutex *) (((((UAddr) work) + 7) / 8) * 8);
}
