#include "game/sg_list.h"
#include "game/array_funcs.h"
#include "game/asset_selection.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/sg.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_item_funcs.h"
#include "game/sg_list_funcs.h"

void *SgItem_Ctor(void *p0Arg)
{
    SgItem *p0 = (SgItem *)p0Arg;
    p0->f30 = -1;
    memset(p0, 0, 0x30);
    memset((SgItem *)((char *)p0 + 52), 0, 0x2C);
    return p0;
}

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

extern AssetSelection SgList_GetCurrent(void)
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
