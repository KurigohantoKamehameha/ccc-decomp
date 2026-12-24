#include "game/vec.h"
#include "game/layout.h"
#include "game/battle_hud.h"

template<class T> inline T Cl(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" {
Vec2WA BattleHud_GetMarkerPos(BattleHud *, HudMarker *);
inline void SetPos(Layout *l, const Vec2WA &v) { Vec2WA *d = (Vec2WA *)&l->pos; *d = v; }
int Layout_IsMotionStop(void *);
void Layout_PlayMotion(void *, int, int, int);
void BattleHud_SetNumber(void *, int, int);
void Layout_Update(void *);
void BattleHud_UpdateRecovery(BattleHud *s)
{
    Vec2WA pos;
    for (int i = 0; i < 2; i++) {
        if (!s->recoveryMarkers[i].on)
            continue;
        bool found = false;
        for (int j = 0; j < 2; j++)
            if (s->damageMarkers[j].on && s->recoveryMarkers[i].unit == s->damageMarkers[j].unit)
                found = true;
        int off = 0;
        if (found)
            off = -20;
        s->recoveryMarkers[i].z = off;
        pos = BattleHud_GetMarkerPos(s, &s->recoveryMarkers[i]);
        SetPos(&s->recoveryLayouts[i], pos);
        if (Layout_IsMotionStop(&s->recoveryLayouts[i])) {
            if (s->recoveryMarkers[i].next == -1) {
                s->recoveryMarkers[i].on = 0;
            } else {
                s->recoveryMarkers[i].next = Cl<int>(s->recoveryMarkers[i].next, 0, 99999);
                Layout_PlayMotion(&s->recoveryLayouts[i], 4, 1, 0);
                BattleHud_SetNumber(&s->recoveryLayouts[i], s->recoveryMarkers[i].next, 0x1090016);
                s->recoveryMarkers[i].next = -1;
            }
        }
        Layout_Update(&s->recoveryLayouts[i]);
    }
}
}
