#include "game/layout.h"

extern "C" int Layout_Update(Layout *, int, int, int);

extern "C" int MenuIndicator_Update(Layout *layout, int b, int c, int d)
{
    return Layout_Update(layout, b, c, d);
}
