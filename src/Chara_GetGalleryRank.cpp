#include "game/chara_funcs.h"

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
extern "C" void SgEntry_Dtor(GalleryGroup *, int);

int Chara_GetGalleryRank(int kind)
{
    int result = 0;
    int group = -1;
    switch (kind) {
    case 2:
        group = 0;
        break;
    case 3:
        group = 1;
        break;
    case 0x22:
        group = 2;
        break;
    case 0xF:
        group = 3;
        break;
    case 0x24:
    case 0x25:
        group = 4;
        break;
    case 0x23:
        group = 5;
        break;
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
        group = 6;
        break;
    case 0x27:
        group = 7;
        break;
    case 0x28:
        group = 8;
        break;
    }
    GalleryGroup entry = SgEntry_Get(group);
    if (entry.flags.available)
        result = entry.unlockedCount;
    SgEntry_Dtor(&entry, 2);
    return result;
}
