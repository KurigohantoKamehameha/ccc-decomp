#include "game/funcs.h"
#include "game/actor.h"
typedef unsigned int uint;
extern char s_weapon_00Shape[1];
extern char s_weapon_01Shape[1];
extern char s_weapon_02Shape[1];
extern char s_weapon_03Shape[1];
extern char s_weapon_04Shape[1];
extern char s_weapon_05Shape[1];
extern char s_weapon_06Shape[1];
void Actor_ShowWeapon(Actor *param_1, uint param_2, int param_3)
{
  char *local_20[7];
  local_20[0] = s_weapon_00Shape;
  local_20[1] = s_weapon_01Shape;
  local_20[2] = s_weapon_02Shape;
  local_20[3] = s_weapon_03Shape;
  local_20[4] = s_weapon_04Shape;
  local_20[5] = s_weapon_05Shape;
  local_20[6] = s_weapon_06Shape;
  if (param_2 < 7)
  {
    Model_ShowMesh( (char *)&param_1->resource, local_20[param_2], (unsigned char) (param_3 != 0));
  }
  return;
}
