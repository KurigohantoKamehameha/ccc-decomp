extern "C" {
#include "game/chara_pack_entry.h"
void CharaPackEntry_Ctor(CharaPackEntry *);
void CharaPackEntry_Dtor(CharaPackEntry *, int);
void CharaPack_Release2(CharaPackEntry *);

void CharaPack_ResetAll(void)
{
    CharaPackEntry *entry = 0;
    for (int i = 0; i < 50; i++) {
        entry = &g_CharaPackEntries[i];
        if (entry->fields.data) {
            CharaPack_Release2(entry);
            CharaPackEntry tmp;
            CharaPackEntry_Ctor(&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor(&tmp, 2);
        }
    }
}
}
