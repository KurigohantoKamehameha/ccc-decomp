#include "game/install_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Install_SetTitle(int arg0, int arg1)
{
    if (arg1 != 0) {
        memcpy((void *)(arg0 + 0x58), (const void *)arg1, strlen((const char *)arg1));
    }
}

#ifdef __cplusplus
}
#endif
