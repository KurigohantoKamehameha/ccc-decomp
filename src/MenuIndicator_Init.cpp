#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"

extern "C" {
void MenuIndicator_Init(Layout *indicator)
{
    Layout_Setup(indicator, 0x40A, 0x40A, 0x134, 0, 0);
    Layout_SetPart(indicator, 0, 0x134000F);
    Layout_TryPlayMotion(indicator, 0, 1, 0);
    Layout_SetLayer(indicator, 0);
    Layout_SetPriority(indicator, 0xE);
}
}
