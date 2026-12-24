#include "game/chara_pack_funcs.h"
#include "game/chara_pack_entry.h"

struct Entry {
    int used;
    char p4[0x74];
    int id;
    int kind;
    char p80[28];
    int value;
    char q[32];
};

void CharaPack_SetBattleEnemyId(int id, int value)
{
    Entry *entry = 0;
    int i = 0;
    Entry *cursor = (Entry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->used && entry->id == id) {
            entry->value = value;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}
