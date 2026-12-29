#include "game/array_funcs.h"
#include "game/mem_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_list.h"
#include "game/sg_list_funcs.h"

GalleryList *SgList_Ctor(GalleryList *list)
{
    __vec_new(list, 9, 0x10, SgEntry_Ctor);
    list->count = 0;
    for (int i = 0; i < 9; i++) {
        list->ids[i] = 9;
        list->variants[i] = 0xC;
        list->images[i] = 0x2580001;
    }
    return list;
}

void SgList_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
