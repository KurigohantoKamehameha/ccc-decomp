#include "game/status_list_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_StatusPool;
extern int g_StatusList;

void StatusList_RemoveByKey(int arg0, int arg1, int arg2, int arg3)
{
    int *temp_a0;
    void *var_s1;

    if (g_StatusPool != 0) {
        var_s1 = (*(void **)((char *)(&g_StatusList) + 4));
        if (var_s1 != &g_StatusList) {
            do {
                temp_a0 = (*(int **)((char *)var_s1 + 0));
                var_s1 = (*(void **)((char *)var_s1 + 4));
                if (*temp_a0 == arg0) {
                    StatusList_Remove((int)temp_a0);
                }
            } while (var_s1 != &g_StatusList);
        }
    }
}

#ifdef __cplusplus
}
#endif
