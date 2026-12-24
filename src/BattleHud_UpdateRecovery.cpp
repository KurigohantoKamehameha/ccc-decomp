#include "game/vec.h"
#include "game/layout.h"
#include "game/battle_hud.h"

template <class T> inline T Cl(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

extern "C" {
Vec2WA BattleHud_GetMarkerPos(BattleHud *, HudMarker *);

inline void SetPos(Layout *l, const Vec2WA &v)
{
    Vec2WA *d = (Vec2WA *)&l->pos;
    *d = v;
}

int Layout_IsMotionStop(void *);
void Layout_PlayMotion(void *, int, int, int);
void BattleHud_SetNumber(void *, int, int);
void Layout_Update(void *);

void BattleHud_UpdateRecovery(BattleHud *hud)
{
    Vec2WA pos;
    for (int i = 0; i < 2; i++) {
        if (!hud->recoveryMarkers[i].on)
            continue;
        bool found = false;
        for (int j = 0; j < 2; j++)
            if (hud->damageMarkers[j].on && hud->recoveryMarkers[i].unit == hud->damageMarkers[j].unit)
                found = true;
        int off = 0;
        if (found)
            off = -20;
        hud->recoveryMarkers[i].z = off;
        pos = BattleHud_GetMarkerPos(hud, &hud->recoveryMarkers[i]);
        SetPos(&hud->recoveryLayouts[i], pos);
        if (Layout_IsMotionStop(&hud->recoveryLayouts[i])) {
            if (hud->recoveryMarkers[i].next == -1) {
                hud->recoveryMarkers[i].on = 0;
            } else {
                hud->recoveryMarkers[i].next = Cl<int>(hud->recoveryMarkers[i].next, 0, 99999);
                Layout_PlayMotion(&hud->recoveryLayouts[i], 4, 1, 0);
                BattleHud_SetNumber(&hud->recoveryLayouts[i], hud->recoveryMarkers[i].next, 0x1090016);
                hud->recoveryMarkers[i].next = -1;
            }
        }
        Layout_Update(&hud->recoveryLayouts[i]);
    }
}
}
