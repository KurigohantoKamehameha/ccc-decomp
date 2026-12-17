#include "game/asset_selection.h"

struct SelectionTable {
    AssetSelection entries[9];
    int keys[9];
    int values[9];
    int flags[9];
    int count;
};

extern "C" AssetSelection *func_088A3D24(AssetSelection *);
extern "C" SelectionTable func_088A46D8(void);
extern "C" void func_088A3D70(SelectionTable *);
extern "C" int func_088A46A4(int);

extern "C" AssetSelection func_088A3E14(void)
{
    AssetSelection empty;
    func_088A3D24(&empty);
    SelectionTable source;
    source = func_088A46D8();
    SelectionTable available;
    func_088A3D70(&available);
    for (int i = 0; i < source.count; ++i) {
        if (func_088A46A4(source.keys[i])) {
            int slot = available.count;
            available.flags[slot] = source.flags[i];
            available.keys[slot] = source.keys[i];
            available.values[slot] = source.values[i];
            available.entries[slot] = source.entries[i];
            ++available.count;
        }
    }
    for (int i = 0; i < available.count; ++i) {
        if (!available.entries[i].used) {
            return available.entries[i];
        }
    }
    return empty;
}
