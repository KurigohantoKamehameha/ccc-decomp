#include "game/asset_selection.h"

struct SelectionTable {
    AssetSelection entries[9];
    int keys[9];
    int values[9];
    int flags[9];
    int count;
};

extern "C" AssetSelection *SgEntry_Ctor(AssetSelection *);
extern "C" SelectionTable SgList_Get(void);
extern "C" void SgList_Ctor(SelectionTable *);
extern "C" int SgEntry_IsUnlockedByFlag71(int);

extern "C" AssetSelection SgList_GetCurrent(void)
{
    AssetSelection empty;
    SgEntry_Ctor(&empty);
    SelectionTable source;
    source = SgList_Get();
    SelectionTable available;
    SgList_Ctor(&available);
    for (int i = 0; i < source.count; ++i) {
        if (SgEntry_IsUnlockedByFlag71(source.keys[i])) {
            int slot = available.count;
            available.flags[slot] = source.flags[i];
            available.keys[slot] = source.keys[i];
            available.values[slot] = source.values[i];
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
