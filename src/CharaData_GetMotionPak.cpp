#include "game/character_data.h"

extern "C" {
int MotionPak_AddRef(int);
int MotionPak_Load(int, int);

int CharaData_GetMotionPak(
    struct CharacterData *data, int i, int *out, int name, unsigned char flag, unsigned char pooled)
{
    int r = 1;
    if (data && !flag && data->motionPaks[i]) {
        *out = MotionPak_AddRef((int)data->motionPaks[i]);
        return r;
    }
    *out = MotionPak_Load(name, pooled);
    return r;
}
}
