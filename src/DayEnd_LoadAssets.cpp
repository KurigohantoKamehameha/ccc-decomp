extern "C" {
extern int D_089BBBC0;
extern int D_089BBBE0;
extern char D_089BBBF0[1];
extern char D_089BBC0C[1];
extern char D_089BBC2C[1];
extern int g_Sound;

int LayoutRes_Load(...);
int ResTable_Add(...);
int TexBank_Load(...);
int Sound_LoadBank(...);
int DayEnd_SetState(...);

extern int g_DayEndPos[2];

void DayEnd_LoadAssets(int param_1)

{
    int iVar1;

    if (*(int *)(param_1 + 0xc0) == 0) {
        g_DayEndPos[0] = 0;
        g_DayEndPos[1] = 0;
        iVar1 = LayoutRes_Load(D_089BBBF0, 0x43d, 1);
        if (((iVar1 == 0) || (iVar1 = ResTable_Add(D_089BBC0C, 0x43d), iVar1 == 0)) ||
            (iVar1 = TexBank_Load(D_089BBC2C, 0x271, 0), iVar1 == 0)) {
            DayEnd_SetState(param_1 + 0xb0, &D_089BBBE0, 0);
        } else {
            Sound_LoadBank(g_Sound, 7);
            DayEnd_SetState(param_1 + 0xb0, &D_089BBBC0, 0);
        }
    }
    return;
}
}
