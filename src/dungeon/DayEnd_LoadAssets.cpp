#include "game/screen_state.h"
#include "game/day_end_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern const ScreenStateFunc D_089BBBC0;
extern const ScreenStateFunc D_089BBBE0;

extern int g_DayEndPos[2];

void DayEnd_LoadAssets(int param_1)
{
    int iVar1;

    if (*(int *)(param_1 + 0xc0) == 0) {
        g_DayEndPos[0] = 0;
        g_DayEndPos[1] = 0;
        iVar1 = (int)LayoutRes_Load("interface/dayend/dayend.dat", 0x43d, (void *)1);
        if (((iVar1 == 0) || (iVar1 = (int)ResTable_Add("interface/dayend/dayend_mot.mob", 0x43d), iVar1 == 0)) ||
            (iVar1 = TexBank_Load("interface/dayend/dayend.txb", 0x271, 0), iVar1 == 0)) {
            DayEnd_SetState((ScreenState *)(param_1 + 0xb0), D_089BBBE0, 0);
        } else {
            Sound_LoadBank((Sound *)g_Sound, 7);
            DayEnd_SetState((ScreenState *)(param_1 + 0xb0), D_089BBBC0, 0);
        }
    }
    return;
}
}
