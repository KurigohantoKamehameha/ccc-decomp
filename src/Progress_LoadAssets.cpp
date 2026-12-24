#include "game/layout.h"
#include "game/progress.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/progress_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct AssetBuffer
{
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct StateHandler StateHandler;

extern unsigned int g_LayoutHidden;

extern AssetBuffer g_ProgressText;
extern const char s_interface_progress_pro_all_dat[1];
extern const char s_interface_progress_pgst_mot_mob[1];
extern const char s_interface_progress_0000_txb[1];
extern const StateHandler Progress_Unload_method;
extern const StateHandler Progress_UpdateMain_method;
extern void Progress_SetState(ScreenState *, const StateHandler *, unsigned char);

void Progress_LoadAssets(Progress *menu)
{
    switch (menu->state.phase) {
    case 0: {
        g_ProgressText.data = 0;
        g_ProgressText.size = 0;
        if (!LayoutRes_Load(s_interface_progress_pro_all_dat, 0x443, (void *)1)) {
            Progress_SetState(&menu->state, &Progress_Unload_method, 0);
        }
        if (!ResTable_Add(s_interface_progress_pgst_mot_mob, 0x443)) {
            Progress_SetState(&menu->state, &Progress_Unload_method, 0);
        }
        if (!TexBank_Load((char *)s_interface_progress_0000_txb, 0x192, 0)) {
            Progress_SetState(&menu->state, &Progress_Unload_method, 0);
        }
        Progress_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x443, 0x443, 0x192, 1, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        Layout_SetLayer(layout, 1);
        Progress_SetState(&menu->state, &Progress_UpdateMain_method, 0);
        break;
    }
    }
}
}
