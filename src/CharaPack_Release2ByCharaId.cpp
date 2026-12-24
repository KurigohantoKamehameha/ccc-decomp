#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_entry.h"

extern "C" {
typedef struct Block
{
    int words[2];
} Block;

typedef union Entry
{
    struct {
        void *data;
        char pad[0x74];
        int id1, id2;
    } fields;

    Block blocks[24];
} Entry;

extern void CharaPack_Release2(Entry *);

void CharaPack_Release2ByCharaId(int id)
{
    Entry tmp;
    int i = 0;
    Entry *entry = (Entry *)(g_CharaPackEntries + i);
    do {
        Entry *current = entry;
        if (current->fields.id2 == id && current->fields.data) {
            CharaPack_Release2(current);
            CharaPackEntry_Ctor((CharaPackInfo *)&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor((CharaPackInfo *)&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}
}
