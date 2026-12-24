#include "game/layout.h"
#include "game/battle_hud.h"

struct __attribute__((aligned(16))) P2 { float x, y; int z, w; P2() {} P2(float a, float b) { x = a; y = b; } };
extern "C" P2 BattleHud_GetMarkerPos(BattleHud *, HudMarker *);
extern "C" int Layout_IsMotionStop(void *);
extern "C" void Layout_Update(void *);
inline void SetPos(Layout *l, const P2 &v) { P2 *d = (P2 *)&l->pos; *d = v; }
extern "C" void BattleHud_UpdateDamage(BattleHud *hud)
{
    P2 pos;
    for (int i = 0; i < 2; i++) {
        if (hud->damageMarkers[i].on) {
            pos = BattleHud_GetMarkerPos(hud, &hud->damageMarkers[i]);
            SetPos(&hud->damageLayouts[i], pos);
            if (Layout_IsMotionStop(&hud->damageLayouts[i]))
                hud->damageMarkers[i].on = 0;
            Layout_Update(&hud->damageLayouts[i]);
        }
        switch (i) {
        case 0:
            P2 a(135.0f, 256.0f);
            *(P2 *)&hud->damageSurfaces[i] = a;
            break;
        case 1:
            P2 b(290.0f, 256.0f);
            *(P2 *)&hud->damageSurfaces[i] = b;
            break;
        }
    }
}
