#include "game/screen_state.h"
#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_select_globals.h"
#include "game/sound_globals.h"

extern "C" {
extern char D_089BC8DC[1], D_089BC904[1], D_089BC92C[1], D_089BC954[1], D_089BC980[1];
extern const ScreenStateFunc DungeonSelect_UpdateIntro_method;

void DungeonSelect_LoadAssets(DungeonSelect *dungeonSelect)
{
    switch (dungeonSelect->step) {
    case 0:
        if (LayoutRes_Load(D_089BC8DC, 0x42E, (void *)1) == 0 || LayoutRes_Load(D_089BC904, 0x42F, (void *)1) == 0 ||
            ResTable_Add(D_089BC92C, 0x42E) == 0 || TexBank_Load(D_089BC954, 0x26C, 0) == 0) {
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, D_089BC788, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x42E) != 0 && LayoutRes_CenterScripts(0x42F) != 0) {
            Sound_LoadBank((Sound *)g_Sound, 0xA);
            DungeonSelect_SetPhase((DungeonSelect *)dungeonSelect->state, 1);
            break;
        }
        DungeonSelect_SetState((ScreenState *)dungeonSelect->state, D_089BC788, 0);
        return;
    case 1: {
        unsigned int size = 0;
        void *p;
        p = dungeonSelect->data = File_Load(D_089BC980, 0, (int *)&size, -1, 0, 0);
        if (p != 0) {
            dungeonSelect->entries = p;
            dungeonSelect->entryCount = size / 0x90;
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateIntro_method, 0);
        } else {
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, D_089BC788, 0);
        }
        break;
    }
    }
}
}
