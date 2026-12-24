#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/vec_copy.h"

extern "C" Pos2W BattleHud_GetMarkerPos(BattleHud *, HudMarker *);
extern "C" int Layout_IsMotionStop(void *);
extern "C" void Layout_Update(void *);

inline void SetPos(Layout *l, const Pos2W &v)
{
    Pos2W *d = (Pos2W *)&l->pos;
    *d = v;
}

extern "C" void BattleHud_UpdateDamage(BattleHud *hud)
{
    Pos2W pos;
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
            Pos2W a(135.0f, 256.0f);
            *(Pos2W *)&hud->damageSurfaces[i] = a;
            break;
        case 1:
            Pos2W b(290.0f, 256.0f);
            *(Pos2W *)&hud->damageSurfaces[i] = b;
            break;
        }
    }
}
