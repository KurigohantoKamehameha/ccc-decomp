#include "game/funcs.h"
#include "game/layout.h"
#include "game/progress.h"

extern "C" {
void Layout_SetFlags(Layout *, unsigned int);

typedef struct AssetBuffer
{
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct StateHandler StateHandler;

extern int ResTable_Add(const char *, int);
extern unsigned int g_LayoutHidden;
extern void Layout_Setup(Layout *, int, int, int, int, int);

extern AssetBuffer g_ProgressText;
extern void Layout_SetLayer(Layout *, int);
extern const char s_interface_progress_pro_all_dat[1];
extern const char s_interface_progress_pgst_mot_mob[1];
extern const char s_interface_progress_0000_txb[1];
extern const StateHandler Progress_Unload_method;
extern const StateHandler Progress_UpdateMain_method;
extern void Progress_SetState(ScreenState *, const StateHandler *, unsigned char);
extern void Progress_SetPhase(ScreenState *, int);

void Progress_LoadAssets(Progress *menu)
{
    switch (menu->state.phase) {
    case 0: {
        g_ProgressText.data = 0;
        g_ProgressText.size = 0;
        if (!LayoutRes_Load((void *)s_interface_progress_pro_all_dat, 0x443, (void *)1)) {
            Progress_SetState(&menu->state, &Progress_Unload_method, 0);
        }
        if (!ResTable_Add(s_interface_progress_pgst_mot_mob, 0x443)) {
            Progress_SetState(&menu->state, &Progress_Unload_method, 0);
        }
        if (!TexBank_Load((void *)s_interface_progress_0000_txb, 0x192, 0)) {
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
