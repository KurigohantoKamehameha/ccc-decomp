#include "game/chara_data_funcs.h"
#include "game/motion_pak_funcs.h"

void CharaData_ReleaseMotionPak(CharacterData *characterData, int a, int arg2)
{
    MotionPak_Release((MotionPak *)a);
}
