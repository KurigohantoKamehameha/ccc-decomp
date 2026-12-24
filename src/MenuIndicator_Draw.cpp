#include "game/layout.h"

extern "C" int Layout_Draw(Layout *, int, int, int);

extern "C" void MenuIndicator_Draw(Layout *layout, int b, int c, int d)
{
    Layout_Draw(layout, b, c, d);
}
