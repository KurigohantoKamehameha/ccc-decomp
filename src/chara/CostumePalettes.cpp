#include "game/array_funcs.h"
#include "game/costume_palettes.h"
#include "game/costume_palettes_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette16x32_funcs.h"
#include "game/palette_funcs.h"

CostumePalettes *CostumePalettes_Ctor(CostumePalettes *costume)
{
    __vec_new(costume, 3, sizeof(Palette16x32), Palette16x32_Ctor);
    return costume;
}

void CostumePalettes_Dtor(CostumePalettes *costume, int flags)
{
    if (!costume)
        return;
    __vec_delete(costume, 3, sizeof(Palette16x32), Palette16x32_Dtor, 0, 0);
    if (!(flags & 1))
        return;
    Mem_Free(costume);
}

void CostumePalettes_Copy(CostumePalettes *costume, Palette *first, Palette *second, Palette *third)
{
    Palette_CopyIf16x32(&costume->palettes[0], first);
    Palette_CopyIf16x32(&costume->palettes[1], second);
    Palette_CopyIf16x32(&costume->palettes[2], third);
}
