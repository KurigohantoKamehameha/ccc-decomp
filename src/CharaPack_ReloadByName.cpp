extern "C" {
#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/libc_funcs.h"

void CharaPack_ReloadByName(const char *name)
{
    CharaPackEntry *entry = 0;
    for (int i = 0; i < 50; ++i) {
        entry = &g_CharaPackEntries[i];
        if (entry->fields.data) {
            if (!strcmp(entry->fields.name, name)) {
                CharaPackEntry_Reload((CharaPackInfo *)entry);
                break;
            }
            if (!strcmp(entry->fields.alias, name)) {
                CharaPackEntry_Reload((CharaPackInfo *)entry);
                break;
            }
        }
    }
}
}
