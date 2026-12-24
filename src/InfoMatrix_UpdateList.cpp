#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
extern "C" {

#include "game/asset_selection.h"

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

extern int g_LayoutHidden;
extern const char InfoMatrix_UpdateClose_method[1];
extern void InfoMatrix_PlayPanelMotion(Screen *, int);
extern int InfoMatrixEx_IsMotionStop(Screen *, int);
extern void InfoMatrix_SetPhase(MenuState *, int);
extern void InfoMatrix_SetParam(MenuState *, AssetSelection *);
extern void InfoMatrix_SetState(MenuState *, const char *, int);
extern int MenuInput_IsCirclePressed(int);
extern int MenuInput_IsCrossPressed(int);
extern int InfoMatrix_IsCharaKnown(Screen *, int);
extern void InfoMatrix_SelectChara(Screen *, int);
extern void InfoMatrix_UpdateCharaPanel(Screen *);
extern void InfoMatrix_SetTabImages(Screen *);
extern void InfoMatrixEx_UpdateIcons(Screen *);
extern int MenuInput_SelectUpDown(int *, int, int, int);

void InfoMatrix_UpdateList(Screen *screen)
{
    switch (screen->state.step) {
    case 0:
        Layout_ClearFlags(&screen->first, g_LayoutHidden);
        Layout_ClearFlags(&screen->second, g_LayoutHidden);
        InfoMatrix_PlayPanelMotion(screen, 1);
        InfoMatrix_SetPhase(&screen->state, 1);
        break;
    case 1:
        if (InfoMatrixEx_IsMotionStop(screen, 1))
            InfoMatrix_SetPhase(&screen->state, 2);
        break;
    case 2: {
        AssetSelection *selection = &screen->state.selection;
        int group = selection->group;
        if (MenuInput_IsCirclePressed(-1)) {
            if (InfoMatrix_IsCharaKnown(screen, group) == 1) {
                Se_Play(3);
                InfoMatrix_SelectChara(screen, group);
                InfoMatrix_SetPhase(&screen->state, 3);
            } else {
                Se_Play(7);
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            InfoMatrix_SetPhase(&screen->state, 5);
            Se_Play(5);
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
            InfoMatrix_UpdateCharaPanel(screen);
            InfoMatrix_SetParam(&screen->state, &next);
        }
        break;
    }
    case 3:
        InfoMatrix_PlayPanelMotion(screen, 3);
        InfoMatrix_SetPhase(&screen->state, 4);
        InfoMatrix_SetTabImages(screen);
        InfoMatrixEx_UpdateIcons(screen);
        break;
    case 4:
        if (InfoMatrixEx_IsMotionStop(screen, 3)) {
            InfoMatrix_SetPhase(&screen->state, 0);
            screen->mode = 2;
        }
        break;
    case 5:
        InfoMatrix_PlayPanelMotion(screen, 2);
        InfoMatrix_SetPhase(&screen->state, 6);
        break;
    case 6:
        if (InfoMatrixEx_IsMotionStop(screen, 2))
            InfoMatrix_SetState(&screen->state, InfoMatrix_UpdateClose_method, 0);
        break;
    }
}
}
