#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"

extern "C" {
extern int g_LayoutHidden;
unsigned char Layout_HasFlags(Layout *param_1, unsigned int param_2);
void Layout_Update(Layout *param_1);

void DungeonNext_Update(int param_1)
{
    int iVar1;
    int iVar2;

    iVar2 = param_1 + 0x50;
    iVar1 = Layout_HasFlags((Layout *)iVar2, g_LayoutHidden);
    if (iVar1 == 0) {
        if ((*(int *)(param_1 + 0x58) == 0x13) && (iVar1 = Layout_IsMotionStop((void *)iVar2), iVar1 != 0)) {
            Layout_SetFlags((void *)iVar2, g_LayoutHidden);
            return;
        }
        Layout_Update((Layout *)iVar2);
    }
    return;
}
}
