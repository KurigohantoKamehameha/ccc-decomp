#include "game/funcs.h"
typedef unsigned int uint;
extern char D_089A8238[1];
extern char D_089A8244[1];
extern char D_089A8250[1];
void Actor_SetHair(int param_1, uint param_2, int param_3)
{
  char *local_10[3];
  int new_var;
  local_10[0] = D_089A8238;
  local_10[1] = D_089A8244;
  local_10[2] = D_089A8250;
  if (param_2 < 3)
  {
    Model_ShowShape((uint *) (param_1 + 0x3f0), local_10[param_2], (param_3 != (new_var = 0)) & 0xFF);
  }
  return;
}
