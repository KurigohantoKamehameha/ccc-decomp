#include "game/character_data.h"
#include "game/chara_data_funcs.h"
#include "game/uv_anim_pak_funcs.h"

extern "C" {
int CharaData_GetUvAnimPak(CharacterData *data, int *out, int name, unsigned char flag)
{
    int r = 1;
    if (data && !flag && data->uvAnimPak) {
        *out = (int)UvAnimPak_AddRef((UvAnimPak *)data->uvAnimPak);
        return r;
    }
    *out = (int)UvAnimPak_Load((const char *)name, 0);
    return r;
}
}
