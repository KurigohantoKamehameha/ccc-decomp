#include "game/file_buf_funcs.h"
#include "game/game_over_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/task_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern char s_interface_gameover_gov_bin[1];
extern char s_cgr_01[1];
extern char s_cgr_02[1];
extern char s_csr_00[1];

void GameOver_SetupLayout(int param_1)
{
    unsigned int uVar1;
    unsigned int *puVar2;
    int iVar3;

    FileBuf_Load((FileRef *)(void *)(param_1 + 0x1a0), (int)s_interface_gameover_gov_bin);
    uVar1 = (unsigned int)LayoutRes_Get(0x3d, 1);
    puVar2 = (unsigned int *)Mob_CreateOrFail(1, (Script *)uVar1, -1, 0, 0);
    *(unsigned int **)(param_1 + 0x48) = puVar2;
    *(unsigned int *)puVar2[7] = 0x1a;
    iVar3 = Mob_FindPart((Script *)(*(int *)(*(int *)(param_1 + 0x48) + 4)), s_cgr_01);
    Mob_SetPartPriority((Script *)(*(void **)(*(int *)(param_1 + 0x48) + 4)), iVar3, 0xe);
    iVar3 = Mob_FindPart((Script *)(*(int *)(*(int *)(param_1 + 0x48) + 4)), s_cgr_02);
    Mob_SetPartPriority((Script *)(*(void **)(*(int *)(param_1 + 0x48) + 4)), iVar3, 0xe);
    uVar1 = (unsigned int)LayoutRes_Get(0x3e, 1);
    puVar2 = (unsigned int *)Mob_CreateOrFail(1, (Script *)uVar1, -1, 0, 0);
    *(unsigned int **)(param_1 + 0x4c) = puVar2;
    *(unsigned int *)puVar2[7] = 0x1a;
    *(unsigned int *)(param_1 + 0x54) = 0;
    *(unsigned int *)(param_1 + 0x5c) = 0;
    iVar3 = Mob_FindPart((Script *)(*(int *)(*(int *)(param_1 + 0x4c) + 4)), s_csr_00);
    if (iVar3 != -1) {
        Mob_SetPartFrame((Script *)(*(void **)(*(int *)(param_1 + 0x4c) + 4)), iVar3, 0x134);
        Mob_SetPartImage((Script *)(*(void **)(*(int *)(param_1 + 0x4c) + 4)), iVar3, 0, 0x134000f);
    }
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 7);
    return;
}
}
