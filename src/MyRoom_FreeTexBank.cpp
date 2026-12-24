#include "game/funcs.h"
extern "C" {

#include "game/save.h"
extern Save g_Save;

void MyRoom_FreeTexBank(void)
{
    int id;
    if (g_Save.servantId == 0x11)
        id = 0x29A;
    else if (g_Save.servantId == 0x12)
        id = 0x29B;
    else if (g_Save.servantId == 0x13)
        id = 0x29C;
    else
        id = 0x29D;
    TexBank_Free(id);
}
}
