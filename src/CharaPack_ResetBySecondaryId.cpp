#include "game/chara_pack_entry.h"

extern "C" {
extern void CharaPackEntry_Ctor(CharaPackEntry *);
extern void CharaPackEntry_Dtor(CharaPackEntry *, int);

void CharaPack_ResetBySecondaryId(int id)
{
    CharaPackEntry tmp;
    CharaPackEntry *current = 0;
    int i = 0;
    CharaPackEntry *entry = g_CharaPackEntries + i;
    do {
        current = entry;
        if (current->fields.secondaryId == id && current->fields.data) {
            CharaPackEntry_Ctor(&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor(&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}
}
