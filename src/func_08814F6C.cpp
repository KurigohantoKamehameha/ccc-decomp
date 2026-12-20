extern "C" {
#include "game/chara_pack_entry.h"

extern void func_088095D8(void *, const CharaPackVector *);
void func_08814F6C(int id, const CharaPackVector *value)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = D_08B64450 + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.id == id) {
            entry->fields.rotation = *value;
            entry->fields.rotationDirty = 1;
            if (entry->fields.obj) func_088095D8(entry->fields.obj, value);
            return;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}
}
