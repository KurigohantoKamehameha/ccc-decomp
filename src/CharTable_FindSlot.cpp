#include "game/char_table_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int CharTable_FindSlot(void *arg0, unsigned int arg1, unsigned int arg2)
{
    int temp_a3_2;
    void *temp_a3;

    temp_a3_2 = (*(int *)((char *)arg0 + 0));
    if ((temp_a3_2 != 0) && (arg1 < (unsigned int)(*(unsigned int *)((char *)arg0 + 4)))) {
        temp_a3 = (void *)(temp_a3_2 + (arg1 * 8));
        if (arg2 < (unsigned int)(*(unsigned int *)((char *)temp_a3 + 4))) {
            return (*(int *)((char *)temp_a3 + 0)) + (arg2 * 4);
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
