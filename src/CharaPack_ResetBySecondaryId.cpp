#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_funcs.h"

extern "C" {
void CharaPack_ResetBySecondaryId(int id)
{
    CharaPackEntry tmp;
    CharaPackEntry *current = 0;
    int i = 0;
    CharaPackEntry *entry = g_CharaPackEntries + i;
    do {
        current = entry;
        if (current->fields.secondaryId == id && current->fields.data) {
            CharaPackEntry_Ctor((CharaPackInfo *)&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor((CharaPackInfo *)&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}
}
