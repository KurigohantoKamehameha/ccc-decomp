#include "game/vec.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {
struct Info { char pad0[0x14]; int f14; };

extern char D_089B170C[1];
void Layout_PlayMotion(void *, char *, int, char *);
int sprintf(char *, const char *, ...);
Vec2A func_0885796C(BattleHud *, HudMarker *);
void func_088560B4(Layout *, int, int);
void Layout_ShowPart(void *, int, void *);
void func_088561FC(Layout *, unsigned int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
void func_088570F4(BattleHud *s, int idx, int value, int x, int y, int z, unsigned int flags)
{
    Battle *b = 0;
    b = Battle_Get();
    if (b) {
        bool show = value >= 0;
        int zn = Clamp(value, 0, 99999);
        int one = 1;
        bool side = idx != 0 && idx != 2;
        Layout *l = s->lC0 + side;
        Layout_PlayMotion(l, 0, 1, 0);
        s->f74C[side].on = one;
        BattleUnit *u = At(b->units, idx);
        s->f74C[side].unit = u->f4->side;
        s->f74C[side].x = x;
        s->f74C[side].y = y;
        s->f74C[side].z = z;
        s->f74C[side].value = zn;
        char buf[0x24];
        s->f74C[side].digits = sprintf(buf, D_089B170C, zn);
        Vec2A q = func_0885796C(s, side + s->f74C);
        l->pos = q;
        if (show) {
            int c = 0x1090002;
            if (flags & 0x20000)
                c = 0x1090021;
            func_088560B4(l, zn, c);
        } else {
            for (int i = 0; i < 5; ++i)
                Layout_ShowPart(l, 4 - i, 0);
        }
        flags &= ~0x20000;
        func_088561FC(l, flags);
    }
}
}
