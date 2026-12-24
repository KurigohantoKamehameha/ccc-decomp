#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Surface_Dtor(int, int);

void ItemMenuRow_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        Surface_Dtor(arg0 + 0xF0, 2);
        Surface_Dtor(arg0 + 0xA0, 2);
        Surface_Dtor(arg0 + 0x50, 2);
        Surface_Dtor(arg0, 2);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif
