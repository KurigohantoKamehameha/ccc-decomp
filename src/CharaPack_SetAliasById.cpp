#include "game/vec.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_pack_entry.h"

extern "C" {
typedef struct Vec3W Vec3W;
typedef struct E E;

struct E {
    int used;
    void *obj;
    char p0[0x50 - 8];
    struct Vec3W v;
    char p1[0x78 - 0x60];
    int id;
    char p2[0x9C - 0x7C];
    int val;
    char p3[0xAC - 0xA0];
    unsigned char dirty;
    char p4[0xC0 - 0xAD];
};

extern void CharaPack_SetAliasById(int id, int *a)
{
    for (int i = 0; i < 50; i++) {
        struct E *e = (E *)&g_CharaPackEntries[i];
        if (e->used && (e->id == id)) {
            CharaPackEntry_SetAlias((CharaPackInfo *)e, (int)a);
            do {
            } while (0);
            return;
        }
    }
}
}
