#include "game/unsized.h"
#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/bbc_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern const ScreenStateFunc Advice_ReleasePack_method;
}

extern const char s_interface_bbc_bbc_dat[UNSIZED];
extern const char s_interface_bbc_bbc_mot_mob[UNSIZED];
extern const char s_interface_bbc_bbc_00_txb[UNSIZED];
extern const ScreenStateFunc Bbc_Unload_method;
extern const ScreenStateFunc Advice_UpdateMotion_method;

void Bbc_LoadAssets(Advice *menu)
{
    switch (menu->state.phase) {
    case 0: {
        if (!LayoutRes_Load(s_interface_bbc_bbc_dat, 0x444, (int)1)) {
            Advice_SetState(&menu->state, Bbc_Unload_method, 0);
            return;
        }
        if (!ResTable_Add(s_interface_bbc_bbc_mot_mob, 0x444)) {
            Advice_SetState(&menu->state, Bbc_Unload_method, 0);
            return;
        }
        if (!TexBank_Load((char *)s_interface_bbc_bbc_00_txb, 0x194, 0)) {
            Advice_SetState(&menu->state, Bbc_Unload_method, 0);
            return;
        }
        Advice_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x444, 0x444, 0x194, 1, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        Advice_SetState(&menu->state, Advice_UpdateMotion_method, 0);
        break;
    }
    }
}

void Bbc_Unload(Advice *advice)
{
    Layout_Release(&advice->layout);
    TexBank_Free(0x194);
    ResTable_Remove(0x444);
    LayoutRes_Unload(0x444);
    Advice_SetState(&advice->state, Advice_ReleasePack_method, 0);
}
