extern "C" {
#include "game/chara_pack_entry.h"
#include "game/chara_pack_funcs.h"

CharaPackEntry *CharaPack_FindByCharaId(int id)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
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
