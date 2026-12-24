#include "game/layout_funcs.h"

void Layout_SetPartPulseStepNamed(Layout *layout, const char *name, int step)
{
    Layout_SetPartPulseStep(layout, Layout_FindPart(layout, name), step);
}
