#include "game/sg_list_funcs.h"
#include "game/asset_selection.h"
#include "game/sg_entry_funcs.h"

#include "game/sg_list.h"

extern "C" AssetSelection SgList_GetCurrent(void)
{
    AssetSelection empty;
    SgEntry_Ctor(&empty);
    GalleryList source = SgList_Get();
    GalleryList available;
    SgList_Ctor(&available);
    for (int i = 0; i < source.count; ++i) {
        if (SgEntry_IsUnlockedByFlag71(source.ids[i])) {
            int slot = available.count;
            available.images[slot] = source.images[i];
            available.ids[slot] = source.ids[i];
            available.variants[slot] = source.variants[i];
            available.entries[slot] = source.entries[i];
            ++available.count;
        }
    }
    for (int i = 0; i < available.count; ++i) {
        if (!available.entries[i].cleared) {
            return available.entries[i];
        }
    }
    return empty;
}
