#include "game/ref.h"

typedef struct N N;
typedef struct L L;
typedef struct G G;
struct N
{
  REF(struct N) f0;
  REF(struct N) f4;
  char p[0x28];
  int f30;
};
struct L
{
  REF(struct N) head;
};
struct G
{
  char p[0x3C];
  REF(struct L) f3C;
};
extern REF(struct G) D_08AF0D30;
void func_0896ED08(struct N *);
int func_0896F1FC(struct N *n)
{
  struct N *p;
  struct N *nx = 0;
  for (p = D_08AF0D30->f3C->head; p != 0; p = p->f4)
  {
    if (p == n)
    {
      break;
    }
  }

  if (p == 0)
  {
    return 0;
  }
  if (p->f0)
  {
    p->f0->f4 = p->f4;
  }
  if (p->f4)
  {
    nx = p->f4;
    nx->f0 = p->f0;
    nx = p->f4;
  }
  p->f4 = 0;
  p->f0 = 0;
  func_0896ED08(p);
  if (p == D_08AF0D30->f3C->head)
  {
    D_08AF0D30->f3C->head = nx;
  }
  return 1;
}
