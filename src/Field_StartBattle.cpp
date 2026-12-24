#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"

void Field_StartBattle(int p0, int p1, int p2, int p3, float x0)
{
    int r0 = Field_Get();
    if (r0 == 0) {
        return;
    }
    if (p0 == 0) {
        return;
    }
    if (p1 == 0) {
        return;
    }
    FieldScene_StartBattle((FieldScene *)r0, (Actor *)p0, (Actor *)p1, p2, p3, x0);
    return;
}
