#include "game/screen_state.h"
#include "game/my_room.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/my_room_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern char D_089BD00C[1], D_089BD02C[1], D_089BD050[1], D_089BD070[1], D_089BD08C[1];
extern const ScreenStateFunc D_089BCDB8;
extern const ScreenStateFunc D_089BCD98;

typedef struct Pos {
    int a;
    int b;
} Pos;

extern Pos g_MyRoomPos;

void MyRoom_LoadAssets2(MyRoom *myRoom)
{
    switch (myRoom->step) {
    case 0:
        g_MyRoomPos.a = 0;
        g_MyRoomPos.b = 0;
        if (MyRoom_LoadAssets(myRoom) == 0) {
            MyRoom_SetState((ScreenState *)myRoom->state, D_089BCDB8, 0);
            return;
        }
        if (LayoutRes_Load(D_089BD00C, 0x442, (void *)1) == 0 || LayoutRes_Load(D_089BD02C, 0x445, (void *)1) == 0 ||
            ResTable_Add(D_089BD050, 0x442) == 0 || TexBank_Load(D_089BD070, 0x299, 0) == 0) {
            MyRoom_SetState((ScreenState *)myRoom->state, D_089BCDB8, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x442) != 0 && LayoutRes_CenterScripts(0x445) != 0) {
            Sound_LoadBank((Sound *)g_Sound, 4);
            Sound_LoadBank((Sound *)g_Sound, 0x58);
            MyRoom_SetPhase((MyRoom *)myRoom->state, 1);
            break;
        }
        MyRoom_SetState((ScreenState *)myRoom->state, D_089BCDB8, 0);
        return;
    case 1:
        if (FileRef_Load((int)D_089BD08C, (FileRef *)&g_MyRoomPos.a, (int)&g_MyRoomPos.b) == 0) {
            MyRoom_SetState((ScreenState *)myRoom->state, D_089BCDB8, 0);
            break;
        }
        FileRef_Set((PopupDialog *)myRoom->file, g_MyRoomPos.a, g_MyRoomPos.b);
        MyRoom_SetState((ScreenState *)myRoom->state, D_089BCD98, 0);
        return;
    }
}
}
