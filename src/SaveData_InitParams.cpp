#include "game/save_data_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int memset(void *, int, int);
int memcpy(void *, int *, int);
int strcpy(void *, int *);
extern int D_08A1C838;
extern int D_08A1C858;
extern int D_08A1D03C;
extern int D_08A1D084;
extern int D_08A1D090;
extern int *D_08A29A50;
extern int g_SystemDialog;
extern int D_67418;

void SaveData_InitParams(int *saveDialog, void *arg1)
{
    memset(arg1, 0, 0x600);
    SaveData_SetSystemParams(g_SystemDialog, (Param *)arg1);
    (*(int *)((char *)arg1 + 0)) = 0x600;
    (*(int *)((char *)arg1 + 0x38)) = 1;
    strcpy(((void *)((signed char *)arg1 + 0x3C)), &D_08A1D084);
    strcpy(((void *)((signed char *)arg1 + 0x4C)), &D_08A1D03C);
    (*(int **)((char *)arg1 + 0x60)) = &D_08A1C858;
    strcpy(((void *)((signed char *)arg1 + 0x64)), &D_08A1D090);
    (*(int *)((char *)arg1 + 0x74)) = (int)*saveDialog;
    (*(int **)((char *)arg1 + 0x78)) = &D_67418;
    (*(int **)((char *)arg1 + 0x7C)) = &D_67418;
    strcpy(((void *)((signed char *)arg1 + 0x80)), D_08A29A50);
    (*(signed char *)((char *)arg1 + 0x580)) = 8;
    memcpy(((void *)((signed char *)arg1 + 0x5DC)), &D_08A1C838, 0x10);
    (*(int *)((char *)arg1 + 0x5EC)) = 0;
    (*(int *)((char *)arg1 + 0x5C8)) = 3;
}

#ifdef __cplusplus
}
#endif
