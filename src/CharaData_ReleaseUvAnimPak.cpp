#include "game/chara_data_funcs.h"
#include "game/uv_anim_pak_funcs.h"

void CharaData_ReleaseUvAnimPak(CharacterData *characterData, int a)
{
    UvAnimPak_Release((UvAnimPak *)a);
}
