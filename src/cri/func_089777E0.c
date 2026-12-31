#include "game/ref.h"
#include "game/addr.h"

typedef struct G G;
typedef struct T T;
struct G
{
  int p[3];
  int fC;
};
extern REF(struct G) D_08AF1440;
struct T
{
  int f0;
  int f4;
  int f8;
  int fC;
};
unsigned int func_0897C1E8(Addr);
void func_0897C300(Addr, int *);
void func_0897AC98(Addr);
void func_08984F9C(Addr, struct T *);
struct T *func_089777E0(struct T *t, int force)
{
  int st;
  if (t->fC != 0)
  {
    if (force == 0)
    {
      func_0897C300(t->fC, &st);
      if (st == 1)
      {
        if (t->f8 == 1)
        {
          func_0897C1E8(t->fC);
          t->f8 = 2;
        }
        return t;
      }
    }
    else
    {
      func_0897C1E8(t->fC);
    }
    func_0897AC98(t->fC);
    t->fC = 0;
  }
  if (D_08AF1440->fC != 0)
  {
    func_08984F9C(D_08AF1440->fC, t);
  }
  return 0;
}
