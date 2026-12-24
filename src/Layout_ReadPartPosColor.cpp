#include "game/layout.h"
struct Color;

extern "C" {
int Layout_ReadPartPos3(...);
int Layout_GetPartColor(...);

void Layout_ReadPartPosColor(Layout *layout, int part, void *pos, Color *color)
{
    unsigned int uVar1;

    Layout_ReadPartPos3(layout, part, (int)pos);
    uVar1 = Layout_GetPartColor(layout, part);
    *((unsigned int *)color) = uVar1;
    return;
}
}
