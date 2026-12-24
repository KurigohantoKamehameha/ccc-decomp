#include "game/screen_state.h"
#include "game/layout_funcs.h"
#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"
#include "game/fade_rect_funcs.h"

extern "C" {
extern const ScreenStateFunc D_089BC788;

void DungeonSelect_UpdateOpen(DungeonSelect *menu)
{
    switch (menu->step) {
    case 0:
        Layout_PlayMotion(&menu->background, 2, 0, 0);
        Layout_ResetStep(&menu->background);
        if (menu->requestArea >= 0)
            Layout_PlayMotion(&menu->main, 6, 0, 0);
        else
            Layout_PlayMotion(&menu->main, 7, 0, 0);
        FadeRect_FadeOut((FadeRect *)menu->fade);
        DungeonSelect_SetPhase((DungeonSelect *)menu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->background) && Layout_IsMotionStop(&menu->main))
            DungeonSelect_SetState((ScreenState *)menu->state, D_089BC788, 0);
        break;
    }
}
}
