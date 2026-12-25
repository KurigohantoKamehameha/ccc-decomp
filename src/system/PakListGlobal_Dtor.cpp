#include "game/heap_funcs.h"
#include "game/list_link_funcs.h"
#include "game/pak_list_global_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void PakListGlobal_Dtor(int entry, int flag)
{
    if (entry != 0) {
        ListLink_Dtor((ObjFileEntry *)entry, 0);
        if (flag & 1) {
            Heap_FreeOrFail(Heap_Get(3), (void *)entry);
        }
    }
}

#ifdef __cplusplus
}
#endif
