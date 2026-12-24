extern "C" {
void SaveData_FormatDetail(unsigned int param_1, unsigned int param_2, unsigned int *param_3);
void SaveData_FormatTitle(unsigned int param_1, unsigned int param_2, int param_3);

void SaveData_FormatSfo(int *param_1, int param_2)

{
    int iVar1;
    unsigned char auStack_10[4];

    iVar1 = *param_1;
    SaveData_FormatTitle((unsigned int)auStack_10, param_2 + 0x100, iVar1 + 8);
    SaveData_FormatDetail((unsigned int)auStack_10, param_2 + 0x180, (unsigned int *)(iVar1 + 8));
    return;
}
}
