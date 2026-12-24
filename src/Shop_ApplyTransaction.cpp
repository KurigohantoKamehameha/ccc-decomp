#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Inventory_Add(int, int, int);
int Var_AddClamp(int, int, int, int *);
int Money_Add(int, int);
int abs(int);
extern int D_7FFFFFFE;

void Shop_ApplyTransaction(void *arg0)
{
    int temp_s1;

    if (((*(int *)((char *)arg0 + 4)) >= 0) && ((*(int *)((char *)arg0 + 8)) >= 0)) {
        temp_s1 = (*(int *)((char *)arg0 + 0)) - g_Save.money;
        Money_Add(temp_s1, g_Save.money);
        Inventory_Add((*(int *)((char *)arg0 + 4)), (*(int *)((char *)arg0 + 8)), (*(int *)((char *)arg0 + 0xC)));
        Var_AddClamp(0x50, abs(temp_s1), 0, &D_7FFFFFFE);
        (*(int *)((char *)arg0 + 4)) = -1;
        (*(int *)((char *)arg0 + 8)) = -1;
        (*(int *)((char *)arg0 + 0xC)) = 0;
        (*(int *)((char *)arg0 + 0)) = 0;
    }
}

#ifdef __cplusplus
}
#endif
