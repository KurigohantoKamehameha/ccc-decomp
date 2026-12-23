extern "C" {
#include "game/chara_pack_entry.h"
CharaPackEntry *CharaPack_FindByCharaId(int id)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = D_08B64450 + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.secondaryId == id) {
            return entry;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return 0;
}
}
