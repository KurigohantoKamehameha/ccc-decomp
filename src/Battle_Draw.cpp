#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_hud_funcs.h"
#include "game/sound_funcs.h"
#include "game/render_task_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/camera_globals.h"
#include "game/sound_globals.h"
#include "game/chara_ids.h"
extern "C" {
void ScreenFx_SetFilterOn(bool);
void BattleEvent_UpdateDisplay(BattleUnit *, int);

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_Draw(Battle *battle)
{
    int z = 0;
    if (battle->loadState == 5) {
        BattleHud_Draw(battle->hud);
        Battle_DrawPhase(battle);
        RenderTask_DrawAll(battle->script);
        GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
        ScreenFx_SetFilterOn(BattleEffect_GetFieldSlot() == 0);
        int i = 0;
        for (; i < 4; i++) {
            bool iValue = At(battle->units, i) != 0;
            if ((iValue) && (!(0x2000 & battle->flags) || i == 0)) {
                int on = 1;
                int c = BattleEffect_GetFieldSlot();
                if ((*battle->units) && (*battle->units)->kind == CHARA_ARCHER && c == 1)
                    on = 0;
                BattleEvent_UpdateDisplay(At(battle->units, i), on);
            }
        }
        if (!battle->endFadeStarted && !(battle->flags & 0x2000)) {
            ScreenBreak_FadeOut();
            battle->endFadeStarted = 1;
            Sound_PlaySeIndex((Sound *)g_Sound, 0x34, z, 0, 0x7F, 0x40);
        }
        BattleFade_Draw((BattleFade *)g_BattleFadeEffect);
    }
}
}
