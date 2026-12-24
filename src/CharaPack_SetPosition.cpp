extern "C" {
#include "game/chara_pack_entry.h"

extern void Actor_SetPosVec(void *, const CharaPackVector *);
void CharaPack_SetPosition(int id, const CharaPackVector *value)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.id == id) {
            entry->fields.position = *value;
            entry->fields.positionDirty = 1;
            if (entry->fields.obj) Actor_SetPosVec(entry->fields.obj, value);
            return;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}
}
