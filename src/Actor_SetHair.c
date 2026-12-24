#include "game/funcs.h"
#include "game/actor.h"

extern char s_hair_aShape[1];
extern char s_hair_bShape[1];
extern char s_hair_cShape[1];
void Actor_SetHair(Actor *actor, unsigned int param_2, int param_3)
{
  char *local_10[3];
  int new_var;
  local_10[0] = s_hair_aShape;
  local_10[1] = s_hair_bShape;
  local_10[2] = s_hair_cShape;
  if (param_2 < 3)
  {
    Model_ShowMesh((unsigned int *) ((char *)&actor->resource), local_10[param_2], (param_3 != (new_var = 0)) & 0xFF);
  }
  return;
}
