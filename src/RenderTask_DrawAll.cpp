#include "game/render_task_funcs.h"

extern "C" {
void RenderTask_DrawAll(int param_1)
{
    unsigned int *puVar1;
    int iVar2;
    int iVar3;

    iVar3 = 0;
    if (iVar3 < *(int *)(param_1 + 0x84)) {
        iVar2 = 0;
        do {
            puVar1 = (unsigned int *)(*(int *)(param_1 + 0x88) + iVar2);
            if ((*puVar1 & 1) != 0) {
                RenderTask_Draw((MobLayout *)param_1, (Elem *)puVar1);
            }
            iVar3 = iVar3 + 1;
            iVar2 = iVar2 + 0x1e0;
        } while (iVar3 < *(int *)(param_1 + 0x84));
    }
    return;
}
}
