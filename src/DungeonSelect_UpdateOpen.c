#include "game/layout.h"
#include "game/dungeon_select.h"
extern int Layout_IsMotionStop(Layout *);
extern void func_088B6D98(Layout *);
extern void func_088BAA7C(void *);
extern void DungeonSelect_SetState(void *, const char *, int);
extern void DungeonSelect_SetPhase(void *, int);
extern const char D_089BC788[1];

void DungeonSelect_UpdateOpen(DungeonSelect *menu)
{
    switch (menu->step) {
    case 0:
        Layout_PlayMotion(&menu->background, 2, 0, 0);
        func_088B6D98(&menu->background);
        if (menu->cursor >= 0)
            Layout_PlayMotion(&menu->main, 6, 0, 0);
        else
            Layout_PlayMotion(&menu->main, 7, 0, 0);
        func_088BAA7C(menu->surface);
        DungeonSelect_SetPhase(menu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->background) && Layout_IsMotionStop(&menu->main))
            DungeonSelect_SetState(menu->state, D_089BC788, 0);
        break;
    }
}
