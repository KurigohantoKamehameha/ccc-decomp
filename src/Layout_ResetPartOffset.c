#include "game/layout_funcs.h"

extern unsigned int D_08A29360;

void Layout_ResetPartOffset(Layout *l, int part)
{
    Vec3W v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Layout_SetPartOffset3(l, part, &v);
    Layout_ClearPartFlags(l, part, D_08A29360);
}
