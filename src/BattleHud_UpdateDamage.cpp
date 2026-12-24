#include "game/layout.h"
#include "game/battle_hud.h"

struct __attribute__((aligned(16))) P2 { float x, y; int z, w; P2() {} P2(float a, float b) { x = a; y = b; } };
extern "C" P2 BattleHud_GetMarkerPos(BattleHud *, HudMarker *);
extern "C" int Layout_IsMotionStop(void *);
extern "C" void Layout_Update(void *);
inline void SetPos(Layout *l, const P2 &v) { P2 *d = (P2 *)&l->pos; *d = v; }
extern "C" void BattleHud_UpdateDamage(BattleHud *s)
{
    P2 pos;
    for (int i = 0; i < 2; i++) {
        if (s->damageMarkers[i].on) {
            pos = BattleHud_GetMarkerPos(s, &s->damageMarkers[i]);
            SetPos(&s->damageLayouts[i], pos);
            if (Layout_IsMotionStop(&s->damageLayouts[i]))
                s->damageMarkers[i].on = 0;
            Layout_Update(&s->damageLayouts[i]);
        }
        switch (i) {
        case 0:
            P2 a(135.0f, 256.0f);
            *(P2 *)&s->damageSurfaces[i] = a;
            break;
        case 1:
            P2 b(290.0f, 256.0f);
            *(P2 *)&s->damageSurfaces[i] = b;
            break;
        }
    }
}
