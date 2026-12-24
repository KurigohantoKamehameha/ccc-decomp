#include "game/character_data.h"

int MotionPak_AddRef(int); int MotionPak_Load(int, int);
int CharaData_GetMotionPak(struct CharacterData *data, int i, int *out, int a, unsigned char flag, unsigned char b)
{
    int r = 1;
    if (data && !flag && data->motionPaks[i]) {
        *out = MotionPak_AddRef(data->motionPaks[i]);
        return r;
    }
    *out = MotionPak_Load(a, b);
    return r;
}
