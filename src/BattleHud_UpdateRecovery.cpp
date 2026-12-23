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
        if (!s->f78C[i].on)
            continue;
        bool found = false;
        for (int j = 0; j < 2; j++)
            if (s->f74C[j].on && s->f78C[i].unit == s->f74C[j].unit)
                found = true;
        int off = 0;
        if (found)
            off = -20;
        s->f78C[i].z = off;
        pos = BattleHud_GetMarkerPos(s, &s->f78C[i]);
        SetPos(&s->l240[i], pos);
        if (Layout_IsMotionStop(&s->l240[i])) {
            if (s->f78C[i].next == -1) {
                s->f78C[i].on = 0;
            } else {
                s->f78C[i].next = Cl<int>(s->f78C[i].next, 0, 99999);
                Layout_PlayMotion(&s->l240[i], 4, 1, 0);
                BattleHud_SetNumber(&s->l240[i], s->f78C[i].next, 0x1090016);
                s->f78C[i].next = -1;
            }
        }
        Layout_Update(&s->l240[i]);
    }
}
}
