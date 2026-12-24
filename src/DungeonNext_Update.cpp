#include "game/layout.h"
#include "game/dungeon_next_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"

extern "C" {

void DungeonNext_Update(int param_1)
{
    int iVar1;
    int iVar2;

    iVar2 = param_1 + 0x50;
    iVar1 = Layout_HasFlags((Layout *)iVar2, g_LayoutHidden);
    if (iVar1 == 0) {
        if ((*(int *)(param_1 + 0x58) == 0x13) && (iVar1 = Layout_IsMotionStop((Layout *)iVar2), iVar1 != 0)) {
            Layout_SetFlags((Layout *)iVar2, g_LayoutHidden);
            return;
        }
        Layout_Update((Layout *)iVar2);
    }
    return;
}
}
