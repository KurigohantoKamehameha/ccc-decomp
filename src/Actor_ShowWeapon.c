#include "game/funcs.h"
typedef unsigned int uint;
extern char D_089A8128[1];
extern char D_089A8138[1];
extern char D_089A8148[1];
extern char D_089A8158[1];
extern char D_089A8168[1];
extern char D_089A8178[1];
extern char D_089A8188[1];
void Actor_ShowWeapon(int param_1, uint param_2, int param_3)
{
  char *local_20[7];
  local_20[0] = D_089A8128;
  local_20[1] = D_089A8138;
  local_20[2] = D_089A8148;
  local_20[3] = D_089A8158;
  local_20[4] = D_089A8168;
  local_20[5] = D_089A8178;
  local_20[6] = D_089A8188;
  if (param_2 < 7)
  {
    Model_ShowShape(param_1 + 0x3f0, local_20[param_2], (unsigned char) (param_3 != 0));
  }
  return;
}
