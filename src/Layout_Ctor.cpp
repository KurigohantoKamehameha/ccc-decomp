#include "game/layout_funcs.h"

extern "C" Layout *Layout_Ctor(Layout *l)
{
    Layout_Init(l);
    return l;
}
