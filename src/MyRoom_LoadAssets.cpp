#include "game/save.h"
#include "game/libc_funcs.h"
#include "game/my_room_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/chara_ids.h"

extern "C" {
extern char D_089BCFC0[1], D_089BCFC8[1], D_089BCFDC[1], D_089BCFE8[1], D_089BCFF4[1], D_089BD000[1];

int MyRoom_LoadAssets(MyRoom *myRoom)
{
    char buf[64];
    int id;
    memset(buf, 0, 0x40);
    if (g_Save.servantId == CHARA_SABER) {
        sprintf(buf, D_089BCFC0, D_089BCFC8, D_089BCFDC);
        id = 0x29A;
    } else if (g_Save.servantId == CHARA_ARCHER) {
        sprintf(buf, D_089BCFC0, D_089BCFC8, D_089BCFE8);
        id = 0x29B;
    } else if (g_Save.servantId == CHARA_CASTER) {
        sprintf(buf, D_089BCFC0, D_089BCFC8, D_089BCFF4);
        id = 0x29C;
    } else {
        sprintf(buf, D_089BCFC0, D_089BCFC8, D_089BD000);
        id = 0x29D;
    }
    if (TexBank_Load(buf, id, 0) == 0) {
        return 0;
    }
    return 1;
}
}
