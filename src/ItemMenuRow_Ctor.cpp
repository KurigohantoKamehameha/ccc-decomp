#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
int ItemMenuRow_Ctor(int arg0)
{
    Surface_Ctor((void *)arg0);
    Surface_Ctor((void *)(arg0 + 0x50));
    Surface_Ctor((void *)(arg0 + 0xA0));
    Surface_Ctor((void *)(arg0 + 0xF0));
    return arg0;
}

#ifdef __cplusplus
}
#endif
