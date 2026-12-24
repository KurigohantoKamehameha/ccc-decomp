#include "game/script.h"
#include "game/character_data.h"

typedef unsigned int undefined4;
typedef unsigned int uint;
undefined4 Script_AttachFile(int param_1, int *param_2);
undefined4 CharaData_GetScript(CharacterData *param_1, uint *param_2, undefined4 param_3)
{
  unsigned char new_var;
  if (param_1 == 0)
  {
    Script_LoadFile(param_2, param_3);
    return 1;
  }
  new_var = (!param_3) && (!param_3);
  if (new_var && (!(param_3 & 0xFFFFu)))
  {
  }
  Script_AttachFile(param_2, param_1->file);
  *param_2 = 2 | (*param_2);
  return 1;
}
