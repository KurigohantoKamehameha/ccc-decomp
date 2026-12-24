#include "game/asset_selection.h"

extern "C" {
extern void SgEntry_Ctor(AssetSelection *);
extern const int *SgEntry_GetLevelFlags(int);
extern int Flag_Get(int);
extern unsigned char SgEntry_IsUnlocked(int), SgEntry_IsCleared(int);

void SgEntry_Get(AssetSelection *out, int id)
{
    int i = 0;
    AssetSelection data;
    SgEntry_Ctor(&data);
    const int *flags = SgEntry_GetLevelFlags(id);
    int value = (id * 2);
    int aqcount = 0;
    int aOffset = value + id;
    if (flags) {
        for (i = 0; i < 3; ++flags) {
            if (Flag_Get(*flags))
                ++aqcount;
            ++i;
        }
    }
    if (data.group == 8)
        aOffset -= 3;
    else
        aOffset += aqcount;
    data.unlocked = SgEntry_IsUnlocked(id);
    data.cleared = SgEntry_IsCleared(id);
    data.group = id;
    data.level = aqcount;
    data.value -= aOffset;
    *out = data;
}
}
