#include "game/layout.h"

extern "C" {
int Layout_ReadPartPos3(...);
int Layout_GetPartColor(...);

void Layout_ReadPartPosColor(Layout *layout, int part, int pos, unsigned int *param_4)
{
    unsigned int uVar1;

    Layout_ReadPartPos3(layout, part, pos);
    uVar1 = Layout_GetPartColor(layout, part);
    *param_4 = uVar1;
    return;
}
}
