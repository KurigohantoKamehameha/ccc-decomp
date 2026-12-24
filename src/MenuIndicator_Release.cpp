#include "game/funcs.h"
#include "game/vec.h"
#include "game/layout.h"

extern "C" void Layout_SetAllPartOffsets(Layout *, struct Vec4 *);

extern "C" void MenuIndicator_Release(Layout *layout)
{
    struct Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    Layout_SetAllPartOffsets(layout, &v);
    Layout_Release(layout);
}
