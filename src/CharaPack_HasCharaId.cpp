extern "C" {
#include "game/chara_pack_entry.h"
int CharaPack_HasCharaId(int id)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = D_08B64450 + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.secondaryId == id) {
            return 1;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return 0;
}
}
