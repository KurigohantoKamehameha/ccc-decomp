#include "game/save.h"
#include "game/title_funcs.h"
#include "game/flag_funcs.h"
#include "game/pak_funcs.h"
extern "C" char D_08A1FB48[];

void Title_RequestPack(void)
{
    Pak_Request((char *)((&D_08A1FB48)), 0, -1, 0, 0);
    g_GameState.flags = 0;
    Flag_Set(0x1B, 0);
}
