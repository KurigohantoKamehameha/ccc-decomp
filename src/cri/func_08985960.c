#include "game/addr.h"
extern int D_08AF28B8;
extern int D_08AF2900;
extern int func_08985574(Addr);
extern int func_08985A54();
extern void func_08985960(void)
{
  int new_var;
  if (D_08AF28B8 == 0)
  {
    return;
  }
  if (D_08AF2900 != 0)
  {
    func_08985574(D_08AF2900);
    new_var = D_08AF2900;
    return;
  }
  if (!D_08AF2900)
  {
  }
  if (new_var)
  {
    func_08985A54();
    return;
  }
  else
  {
    func_08985A54();
    return;
  }
}
