#include "game/costume_palettes_funcs.h"
#include "game/palette_funcs.h"

extern "C" {
typedef int code(...);

void CostumePalettes_Copy(CostumePalettes *param_1, Palette *palette, Palette *palette2, Palette *palette22)
{
    Palette_CopyIf16x32(param_1, palette);
    Palette_CopyIf16x32((void *)((int)param_1 + 0x40), palette2);
    Palette_CopyIf16x32((void *)((int)param_1 + 0x80), palette22);
    return;
}
}
