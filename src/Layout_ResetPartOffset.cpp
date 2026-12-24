#include "game/layout_funcs.h"
#include "game/layout_globals.h"

extern "C" {

void Layout_ResetPartOffset(Layout *layout, int part)
{
    Vec3W v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Layout_SetPartOffset3(layout, part, &v);
    Layout_ClearPartFlags(layout, part, g_PartOffset);
}
}
