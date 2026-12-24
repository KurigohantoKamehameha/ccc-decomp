#include "game/bg_field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int BgField_GetModel(void *arg0, int arg1)
{
    if (arg1 < 5) {
        return (*(int *)((char *)arg0 + 8)) + (arg1 * 0x6C0) + 0x10;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
