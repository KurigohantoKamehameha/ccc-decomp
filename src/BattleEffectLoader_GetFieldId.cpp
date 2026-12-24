extern "C" {
unsigned int BattleEffectLoader_FindHouguFieldId(unsigned int param_1, int param_2);

unsigned int BattleEffectLoader_GetFieldId(int unused)
{
    unsigned int uVar1;
    int iVar2;

    iVar2 = *(int *)(unused + 0x39c);
    if (iVar2 == 0) {
        if (*(int *)(unused + 0x390) == 0) {
            return 0xffffffff;
        }
        return *(unsigned int *)(*(int *)(unused + 0x390) + 0x78);
    }
    if (iVar2 == 1) {
        uVar1 = BattleEffectLoader_FindHouguFieldId(unused, 0);
        return uVar1;
    }
    if (iVar2 == 2) {
        uVar1 = BattleEffectLoader_FindHouguFieldId(unused, 1);
        return uVar1;
    }
    return 0xffffffff;
}
}
