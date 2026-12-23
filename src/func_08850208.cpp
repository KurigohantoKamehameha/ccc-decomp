#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {


extern void *g_Camera, *g_Sound, *D_08A286B8;
void func_0885A5BC(struct BattleHud *);
void func_0884EC6C(Battle *);
void RenderTask_DrawAll(int);
void GameCamera_ApplyViewport(void *, int);
int func_0883CD00(void);
void ScreenFx_SetFilterOn(bool);
void BattleEvent_UpdateDisplay(BattleUnit *, int);
void ScreenBreak_FadeOut(void);
void Sound_PlaySeIndex(void *, int, int, int, int, int);
void func_08859150(void *);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
void func_08850208(Battle *b)
{
    int z = 0;
    if (b->fE4 == 5) {
        func_0885A5BC(b->hud);
        func_0884EC6C(b);
        RenderTask_DrawAll(b->script);
        GameCamera_ApplyViewport(g_Camera, 0);
        ScreenFx_SetFilterOn(func_0883CD00() == 0);
        int i = 0;
        for (; i < 4; i++) {
            bool iValue = At(b->units, i) != 0;
            if ((iValue) && (!(0x2000 & b->flags) || i == 0)) {
                int on = 1;
                int c = func_0883CD00();
                if ((*b->units) && (*b->units)->kind == 0x12 && c == 1)
                    on = 0;
                BattleEvent_UpdateDisplay(At(b->units, i), on);
            }
        }
        if (!b->f3C8 && !(b->flags & 0x2000)) {
            ScreenBreak_FadeOut();
            b->f3C8 = 1;
            Sound_PlaySeIndex(g_Sound, 0x34, z, 0, 0x7F, 0x40);
        }
        func_08859150(D_08A286B8);
    }
}
}
