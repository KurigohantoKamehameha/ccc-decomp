extern "C" {
unsigned int BattleHud_UpdateResultEnd(int param_1);

unsigned int Battle_UpdateResultPhase(int param_1)
{
    int iVar1;
    unsigned int uVar2;
    uVar2 = 0;
    *((unsigned int *)(param_1 + 0xdc)) = 8 & 0xFFFFu;
    if (!((*((int *)(param_1 + 0xc0))) == 0)) {
        uVar2 = 1;
    } else {
        iVar1 = BattleHud_UpdateResultEnd(*((unsigned int *)(param_1 + 0x3e0)));
        if (iVar1 != 0) {
            uVar2 = 1;
        }
    }
    return uVar2;
}
}
