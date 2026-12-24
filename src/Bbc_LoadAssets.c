#include "game/screen_state.h"
#include "game/layout.h"
#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"

typedef struct StateHandler StateHandler;

extern unsigned int g_LayoutHidden;

extern const char s_interface_bbc_bbc_dat[1];
extern const char s_interface_bbc_bbc_mot_mob[1];
extern const char s_interface_bbc_bbc_00_txb[1];
extern const ScreenStateFunc Bbc_Unload_method;
extern const ScreenStateFunc Advice_UpdateMotion_method;

void Bbc_LoadAssets(Advice *menu)
{
    switch (menu->state.phase) {
    case 0: {
        if (!LayoutRes_Load(s_interface_bbc_bbc_dat, 0x444, 1)) {
            Advice_SetState(&menu->state, Bbc_Unload_method, 0);
            return;
        }
        if (!ResTable_Add(s_interface_bbc_bbc_mot_mob, 0x444)) {
            Advice_SetState(&menu->state, Bbc_Unload_method, 0);
            return;
        }
        if (!TexBank_Load(s_interface_bbc_bbc_00_txb, 0x194, 0)) {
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
