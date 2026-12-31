#include "game/ref.h"
#include "game/unsized.h"
void func_089874CC(void);
extern int D_08AF279C;
extern char D_08A252BC[UNSIZED];
extern REF(char) D_08AF28B0;
void func_089848B0(int a)
{
  char *new_var;
  func_089874CC();
  D_08AF28B0 = (new_var = D_08A252BC);
  D_08AF279C = a;
}
