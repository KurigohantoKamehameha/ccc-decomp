#include "game/vec.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" { void Layout_PlayMotion(Layout *, int, int, int); Vec2A func_0885796C(BattleHud *, HudMarker *); void func_088560B4(Layout *, int, int); void Layout_ShowPart(Layout *, int, void *); void func_088561FC(Layout *, int); }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
inline void On(HudMarker &m) { m.on = 1; }
extern "C" void func_08857678(BattleHud *s, int idx, int cur, int max, int x, int y, int z, int show)
{
    bool valid = (cur & max) > -1;
    if (valid | show) {
        int v = max;
        if (cur >= 0)
            v = cur;
        int next = -1;
        if ((max | cur) >= 0)
            next = max;
        int value = Clamp(v, 0, 99999);
        bool side = idx != 0 && idx != 2;
        Layout *l = &s->l240[side];
        Layout_PlayMotion(l, 4, 1, 0);
        int col = 0x1090016;
        int on = 1;
        if (cur >= 0)
            col = 0x109000C;
        s->f78C[side].on = on;
        s->f78C[side].unit = idx;
        s->f78C[side].x = x;
        s->f78C[side].y = y;
        s->f78C[side].z = z;
        s->f78C[side].next = next;
        Vec2A q = func_0885796C(s, &s->f78C[side]);
        l->pos = q;
        if (valid)
            func_088560B4(l, value, col);
        else
            for (int j = 0; j < 5; j++)
                Layout_ShowPart(l, 4 - j, 0);
        func_088561FC(l, show);
    }
}
