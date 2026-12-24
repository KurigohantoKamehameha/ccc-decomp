#include "game/vec.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {
void Layout_PlayMotion(Layout *, int, int, int);
Vec2A BattleHud_GetMarkerPos(BattleHud *, HudMarker *);
void BattleHud_SetNumber(Layout *, int, int);
void Layout_ShowPart(Layout *, int, void *);
void BattleHud_SetHitIcons(Layout *, int);
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline void On(HudMarker &m)
{
    m.on = 1;
}

extern "C" void BattleHud_ShowRecovery(BattleHud *hud, int idx, int cur, int max, int x, int y, int z, int show)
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
        Layout *l = &hud->recoveryLayouts[side];
        Layout_PlayMotion(l, 4, 1, 0);
        int col = 0x1090016;
        int on = 1;
        if (cur >= 0)
            col = 0x109000C;
        hud->recoveryMarkers[side].on = on;
        hud->recoveryMarkers[side].unit = idx;
        hud->recoveryMarkers[side].x = x;
        hud->recoveryMarkers[side].y = y;
        hud->recoveryMarkers[side].z = z;
        hud->recoveryMarkers[side].next = next;
        Vec2A q = BattleHud_GetMarkerPos(hud, &hud->recoveryMarkers[side]);
        l->pos = q;
        if (valid)
            BattleHud_SetNumber(l, value, col);
        else
            for (int j = 0; j < 5; j++)
                Layout_ShowPart(l, 4 - j, 0);
        BattleHud_SetHitIcons(l, show);
    }
}
