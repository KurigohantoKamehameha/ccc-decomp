#include "game/character_data.h"
#include "game/chara_data_funcs.h"
#include "game/motion_pak_funcs.h"

extern "C" {
int CharaData_GetMotionPak(CharacterData *data, int i, int *out, int name, unsigned char flag, unsigned char pooled)
{
    int r = 1;
    if (data && !flag && data->motionPaks[i]) {
        *out = (int)MotionPak_AddRef((MotionPak *)data->motionPaks[i]);
        return r;
    }
    *out = (int)MotionPak_Load((const char *)name, pooled);
    return r;
}
}
