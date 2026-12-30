#include "game/unsized.h"
typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0x4];
  int f4;
  int f8;
  int fC;
  int f10;
  int f14;
  int f18;
  int f1C;
  int f20;
};
extern char D_08A21428[UNSIZED];
extern char D_08A21434[UNSIZED];
extern int func_08984A78(int, void *, int);
extern int func_089848EC(int, void *);
extern int criFs_InitializeLibrary(S1 *p0)
{
  unsigned short new_var;
  if (p0->f4 < 0)
  {
    func_08984A78(0, &D_08A21428, -2);
    return -2;
  }
  if (p0->f8 < 0)
  {
    func_08984A78(0, &D_08A21428, -2);
    return -2;
  }
  if (p0->fC < 0)
  {
    func_08984A78(0, &D_08A21428, -2);
    return -2;
  }
  if (p0->f10 < 0)
  {
    func_08984A78(0, &D_08A21428, -2);
    return -2;
  }
  if (p0->f14 < 0)
  {
    func_08984A78(0, &D_08A21428, -2);
    return -2;
  }
  new_var = 0;
  if (p0->f18 < new_var)
  {
    func_08984A78(0, &D_08A21428, -2);
    return -2;
  }
  if (p0->f1C < 0)
  {
    func_08984A78(0, &D_08A21428, -2);
    return -2;
  }
  if ((*p0).f20 < 0)
  {
    func_08984A78(0, &D_08A21428, -2);
    return -2;
  }
  if (p0->f20 == 0)
  {
    func_089848EC(1, &D_08A21434);
  }
  return new_var;
  return new_var;
}
