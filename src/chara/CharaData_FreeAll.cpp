#include "game/chara_data_globals.h"
#include "game/chara_data_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void CharaData_FreeAll(void)
{
    void **temp_s1;
    void **var_a0;
    void *temp_a0;

    var_a0 = (*(void ***)((char *)(&g_CharaDataList) + 4));
    if (var_a0 != &g_CharaDataList) {
        do {
            temp_a0 = *var_a0;
            temp_s1 = (*(void ***)((char *)temp_a0 + 0x27C));
            CharaData_Free(temp_a0);
            var_a0 = temp_s1;
        } while (var_a0 != &g_CharaDataList);
    }
}

#ifdef __cplusplus
}
#endif
