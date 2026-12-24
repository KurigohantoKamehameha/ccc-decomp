#include "game/costume_palettes_funcs.h"
#include "game/mem_funcs.h"
extern "C" char Palette16x32_Dtor[];
extern "C" int __vec_delete(int, int, int, void *, int, int);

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
