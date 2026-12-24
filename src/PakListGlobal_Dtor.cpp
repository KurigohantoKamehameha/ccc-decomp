#include "game/heap_funcs.h"
#include "game/list_link_funcs.h"
#include "game/pak_list_global_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void PakListGlobal_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        ListLink_Dtor((ObjFileEntry *)arg0, 0);
        if (arg1 & 1) {
            Heap_FreeOrFail(Heap_Get(3), (void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif
