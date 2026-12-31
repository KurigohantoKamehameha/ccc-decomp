#include "game/addr.h"
#include "game/unsized.h"
typedef struct S S;
extern char D_08A21DA8[UNSIZED];
extern char D_08A21DB4[UNSIZED];
void func_08984A78(int, const char *, int);
int func_08974404(Addr);
int func_08970E3C(Addr);
struct S
{
  char p[0x1C];
  int f1C;
};
int func_08970F40(struct S *s, int *out)
{
  int b;
  unsigned long long new_var;
  if (out == 0)
  {
    func_08984A78(0, D_08A21DA8, -2);
    return -2;
  }
  *out = 0;
  new_var = func_08974404(s->f1C);
  b = new_var;
  if (b != 0)
  {
    if (func_08970E3C(b) != 0)
    {
      *out = 1;
    }
    return 0;
  }
  func_08984A78(1, D_08A21DB4, -2);
  return 0;
}
