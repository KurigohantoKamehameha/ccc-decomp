#include "game/chara_pack_entry.h"
#include "game/chara_res_funcs.h"

extern "C" {
int CharaRes_AllReady(void)
{
    CharaPackEntry *entry = 0;
    int ready = 1;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->fields.data && !entry->fields.ready) {
            ready = 0;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return ready;
}
}
