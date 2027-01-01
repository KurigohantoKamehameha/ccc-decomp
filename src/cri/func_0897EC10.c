#include "game/addr.h"

typedef struct S S;
struct S
{
  int f0;
};
int func_0897B170(Addr, long long, long long, int, long long);
int func_0897E820(Addr, int);
#ifdef CCC_BIG_ENDIAN
Addr func_0897C370(Addr, long long *);
#else
long long func_0897C370(Addr, long long *);
#endif
long long func_0897EC10(struct S *s, long long a, long long b, int c, long long d)
{
  long long tmp;
  long long r;
  if (b == 0)
  {
    return 0;
  }
  if (func_0897B170(s->f0, a, b, c, d) != 0)
  {
    return -1;
  }
  if (func_0897E820(s->f0, 1) != 2)
  {
    return -1;
  }
  func_0897C370(s->f0, &tmp);
  r = (unsigned)tmp;
  return r;
}
