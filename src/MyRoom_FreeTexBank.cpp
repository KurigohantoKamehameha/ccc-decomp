extern "C" {
#include "game/save.h"
#include "game/my_room_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/chara_ids.h"

void MyRoom_FreeTexBank(MyRoom *myRoom)
{
    int id;
    if (g_Save.servantId == CHARA_SABER)
        id = 0x29A;
    else if (g_Save.servantId == CHARA_ARCHER)
        id = 0x29B;
    else if (g_Save.servantId == CHARA_CASTER)
        id = 0x29C;
    else
        id = 0x29D;
    TexBank_Free(id);
}
}
