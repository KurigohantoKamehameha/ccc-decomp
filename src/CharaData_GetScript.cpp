#include "game/script.h"
#include "game/character_data.h"
#include "game/chara_data_funcs.h"
#include "game/script_funcs.h"

extern "C" {
unsigned int CharaData_GetScript(CharacterData *data, unsigned int *param_2, unsigned int path)
{
    unsigned char new_var;
    if (data == 0) {
        Script_LoadFile((Script *)param_2, (const char *)path);
        return 1;
    }
    new_var = (!path) && (!path);
    if (new_var && (!(path & 0xFFFFu))) {
    }
    Script_AttachFile((Script *)param_2, (int *)data->file);
    *param_2 = 2 | (*param_2);
    return 1;
}
}
