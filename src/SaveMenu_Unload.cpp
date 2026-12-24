#include "game/screen_state.h"
#include "game/layout.h"
#include "game/save_menu.h"
#include "game/field_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/game_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/save_menu_globals.h"

extern "C" {
typedef struct Request {
    int a, b;
    unsigned char c, d;
} Request;

extern const ScreenStateFunc SaveMenu_ReleasePack_method;

void SaveMenu_Unload(SaveMenu *menu)
{
    Request request;
    void *job;
    if (menu->mode == 4) {
        Field_RunScript(0);
        if (menu->resetsState == 1)
            GameState_Set(0);
    }
    request.a = menu->params.cursor;
    request.b = menu->params.f4;
    request.c = 0;
    request.d = 0;
    job = ((char *)&menu->state);
    SaveMenu_SetParam(job, (const SaveMenuParams *)&request);
    MenuIndicator_Release(&menu->indicator);
    Layout_Release(&menu->layout);
    FileRef_Free((FileRef *)((char *)&g_SaveMenuText));
    TexBank_Free(0x133);
    ResTable_Remove(0x405);
    LayoutRes_Unload(0x405);
    SaveMenu_SetState((ScreenState *)job, SaveMenu_ReleasePack_method, 0);
}
}
