#include "game/character_data.h"
#include "game/chara_data_funcs.h"
#include "game/motion_pak_funcs.h"

extern "C" {
int MotionPak_Load(int, int);

int CharaData_GetMotionPak(CharacterData *data, int i, int *out, int name, unsigned char flag, unsigned char pooled)
{
    int r = 1;
    if (data && !flag && data->motionPaks[i]) {
        *out = (int)MotionPak_AddRef((MotionPak *)data->motionPaks[i]);
        return r;
    }
    *out = MotionPak_Load(name, pooled);
    return r;
}
}
