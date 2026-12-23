#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef struct P
{
  int a;
  int b;
} P;
extern P D_089B9518[1];
int IntRing_Get(void *, int *, unsigned int);
void func_0889E138(void *);
void Sg_RefreshListParts(char *o)
{
  int new_var;
  unsigned int i;
  for (i = 0; i < 10; i++)
  {
    int v = -1;
    if (IntRing_Get(o + 0x36C0, &v, i))
    {
      new_var = D_089B9518[i].a;
      Layout_SetPartNamed((Layout *)(o + 0x50), new_var, v);
    }
  }

  func_0889E138(o);
}
