#include "game/field_funcs.h"
extern "C" {
int FieldScene_SetEnabled(int, int, int);

void Field_SetEnabled(int enabled, int skip)
{
    short flag;
    int scene;
    flag = enabled & 0xFF;
    scene = Field_Get();
    if (scene != 0) {
        FieldScene_SetEnabled(scene, flag, skip);
    }
}
}
