#include "game/script.h"
#include "game/character_data.h"

unsigned int Script_AttachFile(int param_1, int *param_2);

unsigned int CharaData_GetScript(CharacterData *data, unsigned int *param_2, unsigned int path)
{
    unsigned char new_var;
    if (data == 0) {
        Script_LoadFile(param_2, path);
        return 1;
    }
    new_var = (!path) && (!path);
    if (new_var && (!(path & 0xFFFFu))) {
    }
    Script_AttachFile(param_2, data->file);
    *param_2 = 2 | (*param_2);
    return 1;
}
