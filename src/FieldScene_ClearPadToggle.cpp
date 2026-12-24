#include "game/field_scene_funcs.h"

struct S {
    char pad[0x1F1];
    unsigned char padToggle;
};

void FieldScene_ClearPadToggle(FieldScene *fieldScene)
{
    S *s = (S *)fieldScene;
    s->padToggle = 0;
}
