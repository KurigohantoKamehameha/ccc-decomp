#include "game/vec.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {
struct Info { char pad0[0x14]; int f14; };

extern char s_fmt_d[1];
void Layout_PlayMotion(void *, char *, int, char *);
int sprintf(char *, const char *, ...);
Vec2A BattleHud_GetMarkerPos(BattleHud *, HudMarker *);
void BattleHud_SetNumber(Layout *, int, int);
void Layout_ShowPart(void *, int, void *);
void BattleHud_SetHitIcons(Layout *, unsigned int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
void BattleHud_ShowDamage(BattleHud *hud, int idx, int value, int x, int y, int z, unsigned int flags)
{
    Battle *b = 0;
    b = Battle_Get();
    if (b) {
        bool show = value >= 0;
        int zn = Clamp(value, 0, 99999);
        int one = 1;
        bool side = idx != 0 && idx != 2;
        Layout *l = hud->damageLayouts + side;
        Layout_PlayMotion(l, 0, 1, 0);
        hud->damageMarkers[side].on = one;
        BattleUnit *u = At(b->units, idx);
        hud->damageMarkers[side].unit = u->foe->side;
        hud->damageMarkers[side].x = x;
        hud->damageMarkers[side].y = y;
        hud->damageMarkers[side].z = z;
        hud->damageMarkers[side].value = zn;
        char buf[0x24];
        hud->damageMarkers[side].digits = sprintf(buf, s_fmt_d, zn);
        Vec2A q = BattleHud_GetMarkerPos(hud, side + hud->damageMarkers);
        l->pos = q;
        if (show) {
            int c = 0x1090002;
            if (flags & 0x20000)
                c = 0x1090021;
            BattleHud_SetNumber(l, zn, c);
        } else {
            for (int i = 0; i < 5; ++i)
                Layout_ShowPart(l, 4 - i, 0);
        }
        flags &= ~0x20000;
        BattleHud_SetHitIcons(l, flags);
    }
}
}
