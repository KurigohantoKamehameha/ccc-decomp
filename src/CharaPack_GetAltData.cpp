#include "game/chara_pack_funcs.h"
#include "game/chara_pack_entry.h"

struct Entry {
    int used;
    char p4[0x74];
    int id;
    int kind;
    char p80[46];
    unsigned char flag;
    char q[17];
};

int CharaPack_GetAltData(int id)
{
    int result = 0;
    Entry *entry = 0;
    int i = 0;
    Entry *cursor = (Entry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->used && entry->kind == id) {
            result = entry->flag;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return result;
}
