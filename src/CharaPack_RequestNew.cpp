#include "game/chara_pack_funcs.h"
#include "game/chara_pack_entry.h"

struct Entry {
    int used;
    void *obj;
    char p8[0x70];
    int id;
    int kind;
    char p80[0x1C];
    int value;
    int state;
    char pA4[0xA];
    unsigned char ready;
    char pAF[0x11];
};

void CharaPack_RequestNew(const char *name, int a)
{
    for (int i = 0; i < 50; i++) {
        Entry *e = (Entry *)&g_CharaPackEntries[i];
        if (!e->used) {
            e->used = 1;
            CharaPack_RequestByName((int)e, (int)name, a);
            do {
            } while (0);
            return;
        }
    }
}
