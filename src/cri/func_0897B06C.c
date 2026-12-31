#include "game/addr.h"
#include "game/unsized.h"
extern char D_08A23A10[UNSIZED];
void func_08984A78(int, const char *, int);
int func_0897B318(Addr, int, Addr, int, int);
int func_0897B3D0(int, long long, long long, Addr, long long);
int func_0897B06C(int h, int a, int b, long long x, long long y, int z, long long w)
{
  int r;
  r = h == 0;
  if (r)
  {
    func_08984A78(0, D_08A23A10, -2);
    return -2;
  }
  r = func_0897B318(h, 0, b, -1, a);
  if (r != 0)
  {
    return r;
  }
  return func_0897B3D0(h, x, y, z, w);
}
