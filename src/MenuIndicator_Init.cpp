#include "game/layout.h"

extern "C" {
extern void Layout_Setup(Layout *, int, int, int, unsigned char, char);
extern void Layout_SetPart(Layout *, int, int);
extern void Layout_TryPlayMotion(Layout *, int, unsigned char, unsigned char);
extern void Layout_SetLayer(Layout *, int);
extern void Layout_SetPriority(Layout *, int);

void MenuIndicator_Init(Layout *indicator)
{
    Layout_Setup(indicator, 0x40A, 0x40A, 0x134, 0, 0);
    Layout_SetPart(indicator, 0, 0x134000F);
    Layout_TryPlayMotion(indicator, 0, 1, 0);
    Layout_SetLayer(indicator, 0);
    Layout_SetPriority(indicator, 0xE);
}
}
