struct BgField;
extern "C" {
extern char D_08A1FFE4[1];
int Model_SetUvAnim(...);
int UvAnimData_Release(...);
int UvAnimData_LoadFileMode4(...);
int sprintf(...);
int memset(...);

void BgField_ChangeModelTexAnim(BgField *bgField, int param_2, unsigned int param_3)
{
    unsigned int *puVar1;
    unsigned int *puVar2;
    unsigned char auStack_110[256];

    puVar2 = (unsigned int *)(((unsigned int *)bgField)[2] + param_2 * 0x6c0);
    if ((puVar2 != (unsigned int *)0x0) && ((*puVar2 & 1) != 0)) {
        memset(auStack_110, 0, 0xff);
        sprintf(auStack_110, D_08A1FFE4, *((unsigned int *)bgField), param_3);
        puVar1 = puVar2 + 0x90;
        UvAnimData_Release(puVar1);
        UvAnimData_LoadFileMode4(puVar1, auStack_110);
        Model_SetUvAnim(puVar2 + 4, puVar1);
    }
    return;
}
}
