#include "game/addr.h"
#include "game/ref.h"

typedef struct S S;
struct S;
typedef void (*F)(Addr, struct S *);
struct S
{
  char p[0xD2];
  char fD2;
  char q[9];
  REF_OF(F) fDC;
  int fE0;
};
void func_0897AF5C(struct S *s)
{
  int new_var;
  F f = s->fDC;
  new_var = s->fE0;
  if (f != 0)
  {
    s->fD2 = 1;
    f(new_var, s);
    s->fD2 = 0;
  }
}
