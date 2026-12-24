extern "C" {
#include "game/chara_pack_entry.h"
#include "game/actor_funcs.h"
#include "game/chara_pack_funcs.h"

void CharaPack_SetRotation(int id, const CharaPackVector *value)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.id == id) {
            entry->fields.rotation = *value;
            entry->fields.rotationDirty = 1;
            if (entry->fields.obj)
                Actor_SetRotationVec((Actor *)entry->fields.obj, value);
            return;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}
}
