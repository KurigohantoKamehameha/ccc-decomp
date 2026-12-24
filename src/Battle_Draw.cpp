#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {

extern void *g_Camera, *g_Sound, *g_BattleFadeEffect;
void BattleHud_Draw(struct BattleHud *);
void Battle_DrawPhase(Battle *);
void RenderTask_DrawAll(int);
void GameCamera_ApplyViewport(void *, int);
int BattleEffect_GetFieldSlot(void);
void ScreenFx_SetFilterOn(bool);
void BattleEvent_UpdateDisplay(BattleUnit *, int);
void ScreenBreak_FadeOut(void);
void Sound_PlaySeIndex(void *, int, int, int, int, int);
void BattleFade_Draw(void *);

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
        GameCamera_ApplyViewport(g_Camera, 0);
        ScreenFx_SetFilterOn(BattleEffect_GetFieldSlot() == 0);
        int i = 0;
        for (; i < 4; i++) {
            bool iValue = At(battle->units, i) != 0;
            if ((iValue) && (!(0x2000 & battle->flags) || i == 0)) {
                int on = 1;
                int c = BattleEffect_GetFieldSlot();
                if ((*battle->units) && (*battle->units)->kind == 0x12 && c == 1)
                    on = 0;
                BattleEvent_UpdateDisplay(At(battle->units, i), on);
            }
        }
        if (!battle->endFadeStarted && !(battle->flags & 0x2000)) {
            ScreenBreak_FadeOut();
            battle->endFadeStarted = 1;
            Sound_PlaySeIndex(g_Sound, 0x34, z, 0, 0x7F, 0x40);
        }
        BattleFade_Draw(g_BattleFadeEffect);
    }
}
}
