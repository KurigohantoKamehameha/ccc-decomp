#include "game/save_data_funcs.h"
#include "game/save_data_globals.h"
#include "game/system_dialog_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
int memset(void *, int, int);
int memcpy(void *, int *, int);
int strcpy(void *, int *);
extern int D_08A1C838;
extern int D_08A1D084;
extern int *D_08A29A50;

void SaveData_InitParams(int *saveDialog, void *params)
{
    memset(params, 0, 0x600);
    SaveData_SetSystemParams((int)g_SystemDialog, (Param *)params);
    (*(int *)((char *)params + 0)) = 0x600;
    (*(int *)((char *)params + 0x38)) = 1;
    strcpy(((void *)((signed char *)params + 0x3C)), &D_08A1D084);
    strcpy(((void *)((signed char *)params + 0x4C)), (int *)&D_08A1D03C);
    (*(int **)((char *)params + 0x60)) = (int *)&D_08A1C858;
    strcpy(((void *)((signed char *)params + 0x64)), (int *)&D_08A1D090);
    (*(int *)((char *)params + 0x74)) = (int)*saveDialog;
    (*(int **)((char *)params + 0x78)) = (int *)0x67418;
    (*(int **)((char *)params + 0x7C)) = (int *)0x67418;
    strcpy(((void *)((signed char *)params + 0x80)), D_08A29A50);
    (*(signed char *)((char *)params + 0x580)) = 8;
    memcpy(((void *)((signed char *)params + 0x5DC)), &D_08A1C838, 0x10);
    (*(int *)((char *)params + 0x5EC)) = 0;
    (*(int *)((char *)params + 0x5C8)) = 3;
}

#ifdef __cplusplus
}
#endif
