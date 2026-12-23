#include "game/layout_funcs.h"

extern "C" unsigned int D_08A29348;

extern "C" int Layout_IsFadedOut(Layout *l)
{
    return Layout_HasFlags(l, D_08A29348);
}
