#include "game/sg_entry_funcs.h"
#include "game/sg_list_funcs.h"

#include "game/sg_list.h"

GalleryList SgList_Get(void)
{
    GalleryList list;
    SgList_Ctor(&list);
    for (int i = 0; i < 9; ++i) {
        AssetSelection entry = SgEntry_Get(i);
        if (entry.unlocked) {
            list.entries[list.count] = entry;
            list.ids[list.count] = SgEntry_ToIndex(entry.group);
            list.images[list.count] = SgEntry_GetNameImage(list.ids[list.count]);
            list.variants[list.count] = SgEntry_GetVariant(entry.group);
            ++list.count;
        }
    }
    return list;
}
