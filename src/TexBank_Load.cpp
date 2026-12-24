extern "C" {
typedef unsigned int undefined4;
typedef unsigned int uint;
int TexBank_SetSlot(...);
int TexBank_Get(...);
int TexBank_FindFree(...);
int TexPack_Load(...);

undefined4 TexBank_Load(char *param_1, int param_2, uint param_3)
{
    int new_var;
    short new_var2;
    void *pvVar1;
    int *piVar2;
    int local_20;
    new_var2 = param_3 & 0xff;
    do {
    } while (0);
    new_var = TexBank_Get(param_2);
    pvVar1 = (void *)new_var;
    if (pvVar1 != ((void *)(0x0 ^ 0))) {
        return 1;
    }
    piVar2 = (int *)TexBank_FindFree(&local_20);
    if (piVar2 == ((int *)0x0)) {
        return 0;
    }
    TexPack_Load(param_1, piVar2, new_var2);
    TexBank_SetSlot(param_2, local_20);
    *piVar2 = param_2;
    return 1;
}
}
