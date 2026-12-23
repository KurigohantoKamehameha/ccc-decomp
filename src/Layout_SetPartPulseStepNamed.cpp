#include "game/layout_funcs.h"

extern "C" void Layout_SetPartPulseStepNamed(Layout *l, const char *name, int step)
{
    Layout_SetPartPulseStep(l, Layout_FindPart(l, name), step);
}
