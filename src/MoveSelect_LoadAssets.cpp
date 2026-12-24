#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
extern char D_089BCCB8[1];
extern char D_089BCCD8[1];
extern char D_089BCCF8[1];
int Mob_SetPriority(...);
void Mob_MoveRootParts(int param_1, float *param_2);

void MoveSelect_LoadAssets(void)

{
    int iVar1;
    void *pvVar2;
    float local_20[4];

    local_20[0] = 240.0;
    local_20[1] = 136.0;
    local_20[2] = 0.0;
    LayoutRes_Load(D_089BCCB8, 0x41, (void *)0x1);
    TexBank_Load(D_089BCCD8, 0x112, 0);
    ResTable_Add(D_089BCCF8, 0x18);
    iVar1 = LayoutRes_Get(0x41, 1);
    Mob_MoveRootParts(iVar1, local_20);
    pvVar2 = (void *)LayoutRes_Get(0x41, 1);
    Mob_SetFrame(pvVar2, 0x112);
    pvVar2 = (void *)LayoutRes_Get(0x41, 1);
    Mob_SetPriority(pvVar2, 0xc);
    return;
}
}
