#include "game/chara_data_funcs.h"
#include "game/chara_data_globals.h"

#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif

void *CharaData_FindExact(int arg0, int arg1, int arg2)
{
    void *temp_v0;
    void *var_a3;

    var_a3 = (*(void **)((char *)(&g_CharaDataList) + 4));
    if (var_a3 != &g_CharaDataList) {
    loop_1:
        temp_v0 = (*(void **)((char *)var_a3 + 0));
        if (((*(int *)((char *)temp_v0 + 0)) != arg0) || ((*(int *)((char *)temp_v0 + 0xC)) != arg2) ||
            ((*(int *)((char *)temp_v0 + 0x10)) != arg1)) {
            var_a3 = (*(void **)((char *)var_a3 + 4));
            if (var_a3 == &g_CharaDataList) {
                return NULL;
            }
            goto loop_1;
        }
        return temp_v0;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif
