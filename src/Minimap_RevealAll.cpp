#include "game/area_funcs.h"
#include "game/minimap_funcs.h"
#include "game/save_bit_funcs.h"

extern "C" {
void Minimap_RevealAll(int param_1, unsigned int param_2)
{
    int p0;
    int iVar1;
    int iVar2;
    int p2;
    int p1;

    p0 = Area_GetSaveIndex(param_2);
    if ((p0 != -1) && (param_1 != 0)) {
        p1 = 0;
        iVar2 = (int)*(short *)(*(int *)(param_1 + 4) + 0x24);
        if (p1 < iVar2) {
            iVar1 = (int)*(short *)(*(int *)(param_1 + 4) + 0x26);
            do {
                p2 = 0;
                if (p2 < iVar1) {
                    do {
                        SaveBit_Set(p0, p1, p2);
                        p2 = p2 + 1;
                        iVar1 = (int)*(short *)(*(int *)(param_1 + 4) + 0x26);
                    } while (p2 < iVar1);
                    iVar2 = (int)*(short *)(*(int *)(param_1 + 4) + 0x24);
                }
                p1 = p1 + 1;
            } while (p1 < iVar2);
        }
    }
    return;
}
}
