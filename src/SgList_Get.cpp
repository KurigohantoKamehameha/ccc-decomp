#include "game/sg_list_funcs.h"

struct GroupFlags {
    unsigned char available;
    unsigned char enabled;
};

struct GalleryGroup {
    int group;
    int unlockedCount;
    int remaining;
    GroupFlags flags;
};

extern "C" GalleryGroup SgEntry_Get(int);

struct GalleryList {
    GalleryGroup entries[9];
    int ids[9];
    int variants[9];
    int resources[9];
    int count;
};

extern "C" GalleryList *SgList_Ctor(GalleryList *);
extern "C" int SgEntry_ToIndex(int);
extern "C" int SgEntry_GetNameImage(int);
extern "C" int SgEntry_GetVariant(int);

void SgList_Get(GalleryList *out)
{
    GalleryList list;
    SgList_Ctor(&list);
    for (int i = 0; i < 9; ++i) {
        GalleryGroup entry = SgEntry_Get(i);
        if (entry.flags.available) {
            list.entries[list.count] = entry;
            list.ids[list.count] = SgEntry_ToIndex(entry.group);
            list.resources[list.count] = SgEntry_GetNameImage(list.ids[list.count]);
            list.variants[list.count] = SgEntry_GetVariant(entry.group);
            ++list.count;
        }
    }
    *out = list;
}
