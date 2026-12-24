#include "game/chara_pack_funcs.h"
#include "game/chara_pack_entry.h"

extern "C" {
struct E {
    int data;
    char p[0x78];
    int id;
    char q[0xC0 - 0x80];
};

void CharaPack_UnloadByCharaId(int id)
{
    int i;
    for (i = 0; i < 50; i++) {
        struct E *e = &((E *)g_CharaPackEntries)[i];
        if (e->data && e->id == id)
            CharaPack_Release((CharaPackView *)e);
    }
}
}
