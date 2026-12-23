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
    Layout first; Layout second;
    char pad170[0x1210 - 0x170];
    MenuState state;
    char pad1234[0x1300 - 0x1234];
    int mode;
    char pad1304[8];
    int changed;
};

extern int g_LayoutHidden;
extern const char D_089B6498[1];
extern void func_08885138(Screen *, int);
extern int InfoMatrixEx_IsMotionStop(Screen *, int);
extern void InfoMatrix_SetPhase(MenuState *, int);
extern void InfoMatrix_SetParam(MenuState *, AssetSelection *);
extern void InfoMatrix_SetState(MenuState *, const char *, int);
extern int MenuInput_IsCirclePressed(int);
extern int MenuInput_IsCrossPressed(int);
extern int func_0887D59C(Screen *, int);
extern void func_0887CE44(Screen *, int);
extern void func_0887CF58(Screen *);
extern void func_0887D188(Screen *);
extern void InfoMatrixEx_UpdateIcons(Screen *);
extern int MenuInput_SelectUpDown(int *, int, int, int);

void func_08883864(Screen *screen)
{
    switch (screen->state.step) {
    case 0:
        Layout_ClearFlags(&screen->first, g_LayoutHidden);
        Layout_ClearFlags(&screen->second, g_LayoutHidden);
        func_08885138(screen, 1);
        InfoMatrix_SetPhase(&screen->state, 1);
        break;
    case 1:
        if (InfoMatrixEx_IsMotionStop(screen, 1)) InfoMatrix_SetPhase(&screen->state, 2);
        break;
    case 2: {
        AssetSelection *selection = &screen->state.selection;
        int group = selection->group;
        if (MenuInput_IsCirclePressed(-1)) {
            if (func_0887D59C(screen, group) == 1) {
                Se_Play(3);
                func_0887CE44(screen, group);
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
            next.index = screen->state.selection.index;
            next.value = screen->state.selection.value;
            next.valid = screen->state.selection.valid;
            next.used = screen->state.selection.used;
            int choice = next.group;
            int groupCount = 7;
            if (MenuInput_SelectUpDown(&choice, groupCount, 0, 1) && choice != next.group) {
                next.group = choice;
                screen->changed = 1;
            }
            func_0887CF58(screen);
            InfoMatrix_SetParam(&screen->state, &next);
        }
        break;
    }
    case 3:
        func_08885138(screen, 3);
        InfoMatrix_SetPhase(&screen->state, 4);
        func_0887D188(screen);
        InfoMatrixEx_UpdateIcons(screen);
        break;
    case 4:
        if (InfoMatrixEx_IsMotionStop(screen, 3)) {
            InfoMatrix_SetPhase(&screen->state, 0);
            screen->mode = 2;
        }
        break;
    case 5:
        func_08885138(screen, 2);
        InfoMatrix_SetPhase(&screen->state, 6);
        break;
    case 6:
        if (InfoMatrixEx_IsMotionStop(screen, 2)) InfoMatrix_SetState(&screen->state, D_089B6498, 0);
        break;
    }
}

}
