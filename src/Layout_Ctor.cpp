#include "game/layout_funcs.h"

extern "C" Layout *Layout_Ctor(Layout *layout)
{
    Layout_Init(layout);
    return layout;
}
