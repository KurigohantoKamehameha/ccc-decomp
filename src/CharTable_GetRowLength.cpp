#include "game/char_table_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int CharTable_GetRowLength(void *arg0, unsigned int arg1)
{
    int temp_a2;

    temp_a2 = (*(int *)((char *)arg0 + 0));
    if ((temp_a2 != 0) && (arg1 < (unsigned int)(*(unsigned int *)((char *)arg0 + 4)))) {
        return (*(int *)((char *)((temp_a2 + (arg1 * 8))) + 4));
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
