#include "game/addr.h"
typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0x4];
  int f4;
  char pad8[0x148];
  int f150;
};
extern int func_0897C448(Addr, void *);
extern void *func_08975F3C(S1 *p0)
{
  char *new_var;
  if (p0->f150 != 0)
  {
    return (void *)AS_POINTER( p0->f150);
  }
  new_var = ((char *) p0) + 336;
  if (p0->f4 == 0)
  {
    return 0;
  }
  int r0 = func_0897C448(p0->f4, new_var);
  if (r0 == (-1))
  {
    return 0;
  }
  return (void *)AS_POINTER( p0->f150);
}
