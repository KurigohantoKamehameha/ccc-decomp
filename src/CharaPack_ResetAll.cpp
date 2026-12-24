extern "C" {
#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_funcs.h"

void CharaPack_ResetAll(void)
{
    CharaPackEntry *entry = 0;
    for (int i = 0; i < 50; i++) {
        entry = &g_CharaPackEntries[i];
        if (entry->fields.data) {
            CharaPack_Release2(entry);
            CharaPackEntry tmp;
            CharaPackEntry_Ctor((CharaPackInfo *)&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor((CharaPackInfo *)&tmp, 2);
        }
    }
}
}
