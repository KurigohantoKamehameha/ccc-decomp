#include "game/script.h"
#include "game/character_data.h"

typedef unsigned int undefined4;
typedef unsigned int uint;
undefined4 Script_AttachFile(int param_1, int *param_2);
undefined4 CharaData_GetScript(CharacterData *data, uint *param_2, undefined4 path)
{
  unsigned char new_var;
  if (data == 0)
  {
    Script_LoadFile(param_2, path);
    return 1;
  }
  new_var = (!path) && (!path);
  if (new_var && (!(path & 0xFFFFu)))
  {
  }
  Script_AttachFile(param_2, data->file);
  *param_2 = 2 | (*param_2);
  return 1;
}
