#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Surface_Dtor(int, int);

void EventPicture_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        Surface_Dtor(arg0 + 0x10, 2);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif
