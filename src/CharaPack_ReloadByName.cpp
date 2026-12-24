extern "C" {
#include "game/chara_pack_entry.h"

extern int strcmp(const char *, const char *);
extern void CharaPackEntry_Reload(CharaPackEntry *);

void CharaPack_ReloadByName(const char *name)
{
    CharaPackEntry *entry = 0;
    for (int i = 0; i < 50; ++i) {
        entry = &g_CharaPackEntries[i];
        if (entry->fields.data) {
            if (!strcmp(entry->fields.name, name)) {
                CharaPackEntry_Reload(entry);
                break;
            }
            if (!strcmp(entry->fields.alias, name)) {
                CharaPackEntry_Reload(entry);
                break;
            }
        }
    }
}
}
