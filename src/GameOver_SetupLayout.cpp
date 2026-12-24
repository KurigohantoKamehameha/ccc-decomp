extern "C" {
extern char s_interface_gameover_gov_bin[1];
extern char s_cgr_01[1];
extern char s_cgr_02[1];
extern char s_csr_00[1];
extern int g_RootTask;
int FileBuf_Load(...);
int LayoutRes_Get(...);
int Mob_SetPartFrame(...);
int Mob_SetPartPriority(...);
int Mob_SetPartImage(...);
int Mob_FindPart(...);
int Mob_CreateOrFail(...);
int Task_SetPriority(...);
int Task_AddChild(...);

void GameOver_SetupLayout(int param_1)
{
    unsigned int uVar1;
    unsigned int *puVar2;
    int iVar3;

    FileBuf_Load((void *)(param_1 + 0x1a0), (int)s_interface_gameover_gov_bin);
    uVar1 = LayoutRes_Get(0x3d, 1);
    puVar2 = (unsigned int *)Mob_CreateOrFail(1, uVar1, -1, 0, 0);
    *(unsigned int **)(param_1 + 0x48) = puVar2;
    *(unsigned int *)puVar2[7] = 0x1a;
    iVar3 = Mob_FindPart(*(int *)(*(int *)(param_1 + 0x48) + 4), s_cgr_01);
    Mob_SetPartPriority(*(void **)(*(int *)(param_1 + 0x48) + 4), iVar3, 0xe);
    iVar3 = Mob_FindPart(*(int *)(*(int *)(param_1 + 0x48) + 4), s_cgr_02);
    Mob_SetPartPriority(*(void **)(*(int *)(param_1 + 0x48) + 4), iVar3, 0xe);
    uVar1 = LayoutRes_Get(0x3e, 1);
    puVar2 = (unsigned int *)Mob_CreateOrFail(1, uVar1, -1, 0, 0);
    *(unsigned int **)(param_1 + 0x4c) = puVar2;
    *(unsigned int *)puVar2[7] = 0x1a;
    *(unsigned int *)(param_1 + 0x54) = 0;
    *(unsigned int *)(param_1 + 0x5c) = 0;
    iVar3 = Mob_FindPart(*(int *)(*(int *)(param_1 + 0x4c) + 4), s_csr_00);
    if (iVar3 != -1) {
        Mob_SetPartFrame(*(void **)(*(int *)(param_1 + 0x4c) + 4), iVar3, 0x134);
        Mob_SetPartImage(*(void **)(*(int *)(param_1 + 0x4c) + 4), iVar3, 0, 0x134000f);
    }
    Task_AddChild(g_RootTask, param_1);
    Task_SetPriority(param_1, 7);
    return;
}
}
