#include "game/costume_palettes_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette_funcs.h"

extern "C" {
extern char Palette16x32_Ctor[];
extern int __vec_new(int, int, int, void *);
extern char Palette16x32_Dtor[];
extern int __vec_delete(int, int, int, void *, int, int);
}

int CostumePalettes_Ctor(int p0)
{
    __vec_new(p0, 3, 0x40, (&Palette16x32_Ctor));
    return p0;
}

void CostumePalettes_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    __vec_delete(p0, 3, 0x40, (&Palette16x32_Dtor), 0, 0);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
}

void CostumePalettes_Copy(CostumePalettes *param_1, Palette *palette, Palette *palette2, Palette *palette22)
{
    Palette_CopyIf16x32(param_1, palette);
    Palette_CopyIf16x32((void *)((int)param_1 + 0x40), palette2);
    Palette_CopyIf16x32((void *)((int)param_1 + 0x80), palette22);
    return;
}
