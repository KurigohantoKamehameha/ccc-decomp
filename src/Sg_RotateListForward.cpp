#include "game/layout.h"
#include "game/sg.h"
#include "game/int_ring_funcs.h"
#include "game/layout_funcs.h"
#include "game/sg_funcs.h"
#include "game/sg_globals.h"

extern "C" {

void Sg_RotateListForward(Sg *sg)
{
    unsigned char **ppuVar1;
    int iVar2;
    unsigned char *puVar3;
    unsigned int local_20;

    IntRing_RotateForward((IntRing *)((int *)sg->rings));
    IntRing_RotateForward((IntRing *)((int *)&sg->rings[1]));
    iVar2 = 0;
    ppuVar1 = (unsigned char **)&D_089B9518;
    do {
        puVar3 = *ppuVar1;
        local_20 = 0xffffffff;
        IntRing_Get((IntRing *)((int *)sg->rings), (int *)&local_20, iVar2);
        Layout_SetPartNamed((Layout *)((char *)&sg->layout), (const char *)puVar3, local_20);
        iVar2 = iVar2 + 1;
        ppuVar1 = ppuVar1 + 2;
    } while (iVar2 < 9);
    return;
}
}
