#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/sg.h"

extern "C" {
extern int D_089B9518;
unsigned int IntRing_Get(int *param_1, unsigned int *param_2, unsigned int param_3);
void IntRing_RotateBack(int *param_1);

void Sg_RotateListBack(Sg *sg)
{
    unsigned char **ppuVar1;
    int iVar2;
    unsigned char *puVar3;
    unsigned int local_20;

    IntRing_RotateBack((int *)sg->rings);
    IntRing_RotateBack((int *)&sg->rings[1]);
    iVar2 = 0;
    ppuVar1 = (unsigned char **)&D_089B9518;
    do {
        puVar3 = *ppuVar1;
        local_20 = 0xffffffff;
        IntRing_Get((int *)&sg->rings[1], &local_20, iVar2);
        Layout_SetPartNamed((Layout *)((char *)&sg->layout), (int)puVar3, local_20);
        iVar2 = iVar2 + 1;
        ppuVar1 = ppuVar1 + 2;
    } while (iVar2 < 9);
    return;
}
}
