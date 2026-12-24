#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_funcs.h"

struct E {
    int state;
    char pad[0xC0 - 4];
};

extern "C" E *g_CharaPackEntries;

void CharaPack_UpdateAll(void)
{
    for (int i = 0; i < 50; i++) {
        E *e = &g_CharaPackEntries[i];
        if (e->state == 1)
            CharaPackEntry_Update((CharaPackInfo *)e);
    }
}
