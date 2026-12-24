#include "game/screen_state.h"
#include "game/layout.h"
extern "C" {
#include "game/asset_selection.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/layout_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"
#include "game/layout_globals.h"
#include "game/se_ids.h"

struct MenuState {
    char pad00[16];
    int step;
    AssetSelection selection;
};

struct Screen {
    char pad00[0xB0];
    Layout first;
    Layout second;
    char pad170[0x1210 - 0x170];
    MenuState state;
    char pad1234[0x1300 - 0x1234];
    int mode;
    char pad1304[8];
    int changed;
};

extern const ScreenStateFunc InfoMatrix_UpdateClose_method;

void InfoMatrix_UpdateList(Screen *screen)
{
    switch (screen->state.step) {
    case 0:
        Layout_ClearFlags(&screen->first, g_LayoutHidden);
        Layout_ClearFlags(&screen->second, g_LayoutHidden);
        InfoMatrix_PlayPanelMotion((InfoMatrix *)screen, 1);
        InfoMatrix_SetPhase((ScreenState *)&screen->state, 1);
        break;
    case 1:
        if (InfoMatrixEx_IsMotionStop((InfoMatrix *)screen, 1))
            InfoMatrix_SetPhase((ScreenState *)&screen->state, 2);
        break;
    case 2: {
        AssetSelection *selection = &screen->state.selection;
        int group = selection->group;
        if (MenuInput_IsCirclePressed(-1)) {
            if (InfoMatrix_IsCharaKnown((InfoMatrix *)screen, group) == 1) {
                Se_Play(SE_CONFIRM);
                InfoMatrix_SelectChara((InfoMatrix *)screen, (void *)group);
                InfoMatrix_SetPhase((ScreenState *)&screen->state, 3);
            } else {
                Se_Play(SE_REFUSED);
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            InfoMatrix_SetPhase((ScreenState *)&screen->state, 5);
            Se_Play(SE_CANCEL);
        } else {
            AssetSelection next;
            next.group = screen->state.selection.group;
            next.level = screen->state.selection.level;
            next.value = screen->state.selection.value;
            next.unlocked = screen->state.selection.unlocked;
            next.cleared = screen->state.selection.cleared;
            int choice = next.group;
            int groupCount = 7;
            if (MenuInput_SelectUpDown(&choice, groupCount, 0, 1) && choice != next.group) {
                next.group = choice;
                screen->changed = 1;
            }
            InfoMatrix_UpdateCharaPanel((InfoMatrix *)screen);
            InfoMatrix_SetParam(&screen->state, (const InfoMatrixParams *)&next);
        }
        break;
    }
    case 3:
        InfoMatrix_PlayPanelMotion((InfoMatrix *)screen, 3);
        InfoMatrix_SetPhase((ScreenState *)&screen->state, 4);
        InfoMatrix_SetTabImages((InfoMatrix *)screen);
        InfoMatrixEx_UpdateIcons((InfoMatrix *)screen);
        break;
    case 4:
        if (InfoMatrixEx_IsMotionStop((InfoMatrix *)screen, 3)) {
            InfoMatrix_SetPhase((ScreenState *)&screen->state, 0);
            screen->mode = 2;
        }
        break;
    case 5:
        InfoMatrix_PlayPanelMotion((InfoMatrix *)screen, 2);
        InfoMatrix_SetPhase((ScreenState *)&screen->state, 6);
        break;
    case 6:
        if (InfoMatrixEx_IsMotionStop((InfoMatrix *)screen, 2))
            InfoMatrix_SetState((ScreenState *)&screen->state, InfoMatrix_UpdateClose_method, 0);
        break;
    }
}
}
