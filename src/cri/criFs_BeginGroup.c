#include "game/addr.h"
#include "game/unsized.h"
extern char D_08A21534[UNSIZED];
extern int D_08AF0D00;
extern int func_08973068(void *, Addr, Addr);
extern int func_089848EC(int, void *);
extern int func_08972F80(Addr, Addr);
extern int criFs_BeginGroup(int p0, int p1)
{
  int l0;
  func_08973068(&l0, 0, 0);
  if (l0 != 0)
  {
    func_089848EC(0, &D_08A21534);
    return -1;
  }
  func_08972F80(p0, p1);
  if (D_08AF0D00 != 0)
  {
    ((int (*)(Addr, Addr))AS_POINTER( D_08AF0D00))(p0, p1);
  }
  return 0;
  return 0;
}
