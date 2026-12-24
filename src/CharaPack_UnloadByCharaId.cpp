#include "game/chara_pack_funcs.h"

extern "C" {
struct E {
    int data;
    char p[0x78];
    int id;
    char q[0xC0 - 0x80];
};
extern struct E *g_CharaPackEntries;

void CharaPack_UnloadByCharaId(int id)
{
    int i;
    for (i = 0; i < 50; i++) {
        struct E *e = &g_CharaPackEntries[i];
        if (e->data && e->id == id)
            CharaPack_Release((CharaPackView *)e);
    }
}
}
