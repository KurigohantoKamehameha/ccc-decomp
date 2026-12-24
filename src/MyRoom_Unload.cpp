#include "game/screen_state.h"
#include "game/my_room.h"
#include "game/layout.h"
#include "game/file_ref_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/my_room_funcs.h"
#include "game/npc_pack_funcs.h"
#include "game/player_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"
#include "game/my_room_globals.h"

struct B {
    char pad[0x34];
    char done;
    char pad35[0x44 - 0x35];
    virtual ~B();
};

struct P2 {
    int a;
    int b;
};

extern "C" const ScreenStateFunc D_089BCDC0;

void MyRoom_Unload(MyRoom *myRoom)
{
    if (((B *)myRoom->view))
        ((B *)myRoom->view)->done = 1;
    if (((B *)myRoom->view)) {
        delete ((B *)myRoom->view);
        myRoom->view = 0;
    }
    Player_ReleaseModel();
    NpcPack_Release();
    Layout_Release((Layout *)((char *)myRoom + 0xB0));
    Layout_Release((Layout *)((char *)myRoom + 0x50));
    FileRef_Free((FileRef *)((P2 *)&g_MyRoomPos));
    ((P2 *)&g_MyRoomPos)->a = 0;
    ((P2 *)&g_MyRoomPos)->b = 0;
    FileRef_Free((FileRef *)((P2 *)&g_MyRoomPos));
    Sound_FreeBank((Sound *)g_Sound, 4);
    Sound_FreeBank((Sound *)g_Sound, 0x58);
    MyRoom_FreeTexBank(myRoom);
    TexBank_Free(0x299);
    ResTable_Remove(0x442);
    LayoutRes_Unload(0x445);
    LayoutRes_Unload(0x442);
    MyRoom_SetState((ScreenState *)((char *)myRoom + 0x110), D_089BCDC0, 0);
}
