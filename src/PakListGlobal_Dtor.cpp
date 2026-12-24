#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int ListLink_Dtor(int, int);

void PakListGlobal_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        ListLink_Dtor(arg0, 0);
        if (arg1 & 1) {
            Heap_FreeOrFail(Heap_Get(3), (void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif
