#include "game/ref.h"
#include "game/addr.h"

extern REF(int) D_08AF14DC;
extern REF(int) D_08AF14E0;
extern int D_08A2B7E4;
extern void func_0897C6CC(Addr, unsigned *, int *);
extern void func_0897C104(void *, unsigned, int);
extern void func_0897C8A8(Addr, int, int, long long);
extern void func_08985F94(int);
struct Loader
{
  char pad00[0xA8];
  int reader;
  char padAC[0x54];
  int f100;
  int f104;
  long long offset;
  char pad110[8];
  int f118;
  int f11C;
  long long base;
  char pad128[8];
  int f130;
};
int func_0897BFF4(struct Loader *loader)
{
  int error;
  unsigned status;
  int ready;
  int result = 0;
  func_0897C6CC(loader->reader, &status, &error);
  if (error == -2)
    ready = 1;
  else
  {
    ready = 0;
    if (loader->f130)
      ready = 1;
  }
  func_0897C104(loader, status, error);
  switch (status)
  {
  case 2:
    if (D_08AF14DC != 0)
      break;
    if (!ready)
      goto end;
    break;
  case 3:
    if (D_08AF14E0 != 0)
      break;
    if (!ready)
      goto end;
    break;
  case 5:
    if (!ready)
      goto end;
    break;
  default:
    goto end;
  }
  func_0897C8A8(loader->reader, loader->f100, loader->f118, loader->offset + loader->base);
  func_08985F94(D_08A2B7E4);
  result = 1;
end:
  return result;
}
