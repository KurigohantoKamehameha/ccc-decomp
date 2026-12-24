#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/vec_copy.h"

union LocalColor {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

extern "C" void Flag_Split(unsigned int, int *, int *);

struct BattleUnitView : BattleUnit {
    bool Has(int m) const { return (ailmentFlags & m) != 0; }

    bool Any() const
    {
        for (int i = 0; i < 7; i++)
            for (int j = 0; j < 3; j++)
                if (effects[i].flags[j])
                    return true;
        return false;
    }

    int F140() const { return ailmentFlags; }

    int F158() const { return statusMask; }
};

inline bool AnyN(BattleUnitView *u)
{
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 3; j++)
            if (u->effects[i].flags[j])
                return true;
    return false;
}

inline bool Get(const EffectGroup *f, int q, int r)
{
    return (f->flags[q] & (1 << r)) != 0;
}

inline bool K1(const BattleUnitView *u, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&u->effects[n], q, r);
}

struct BattleView : Battle {
    BattleUnit *Get(int i)
    {
        if (i < 0 || i >= 4)
            return 0;
        BattleUnit **t = units;
        return t[i];
    }
};

extern "C" {
extern const char s_bst_icon_00[1], s_bst_icon_01[1];
int Layout_FindPart(void *, const char *);
void Layout_ReadPartPos3(void *, int, Pos3 *);
LocalColor Layout_GetPartColorNamed(void *, const char *);
int BattleHud_DrawSprite(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
extern const int g_StatusIconEffects[20];
}

extern "C" void BattleHud_DrawStatusIcons(BattleHud *hud, int who)
{
    BattleView *b = (BattleView *)Battle_Get();
    if (!b)
        return;
    BattleUnitView *u = (BattleUnitView *)b->Get(who);
    Pos3 pos;
    LocalColor c;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int x, y, k;
    if (who == 0) {
        Layout_ReadPartPos3(hud, Layout_FindPart(hud, s_bst_icon_00), &pos);
        c = Layout_GetPartColorNamed(hud, s_bst_icon_00);
        float fx = pos.x, fy = pos.y;
        k = hud->supportFlags & 1;
        x = (int)fx;
        y = (int)fy;
    } else {
        Layout_ReadPartPos3(hud, Layout_FindPart(hud, s_bst_icon_01), &pos);
        c = Layout_GetPartColorNamed(hud, s_bst_icon_01);
        float fx = pos.x, fy = pos.y;
        k = hud->supportFlags & 1;
        x = (int)fx;
        y = (int)fy;
    }
    int pri = k ? 14 : 12;
    int step = who == 0 ? 19 : -19;
    int cx = x;
    if (!u)
        return;
    if (u->F140()) {
        int tex = -1;
        if (u->Has(1))
            tex = 0x1F4000D;
        else if (u->Has(2))
            tex = 0x1F4000E;
        else if (u->Has(4))
            tex = 0x1F40004;
        else if (u->Has(8))
            tex = 0x1F40005;
        else if (u->Has(0x20))
            tex = 0x1F400CF;
        if (tex != -1) {
            BattleHud_DrawSprite(
                (float)x, (float)y, 1.0f, 1.0f, 0.0f, (c.a << 24) | 0xFFFFFF, 0, 0, tex, 0, pri, true, true);
            cx += step;
        }
    }
    if (u->statusMask) {
        BattleHud_DrawSprite(
            (float)cx, (float)y, 1.0f, 1.0f, 0.0f, (c.a << 24) | 0xFFFFFF, 0, 0, 0x1F40011, 0, pri, true, true);
        cx += step;
    }
    if (AnyN(u)) {
        for (int i = 0; i < 7; i++) {
            for (unsigned int j = 0; j < 20; j++) {
                int tex = -1;
                if (K1(u, i, g_StatusIconEffects[j])) {
                    int id = g_StatusIconEffects[j];
                    int need = 1;
                    if (id == 0 || id == 1 || id == 4 || id == 12 || id == 13 || id == 14 || id == 15 || id == 16 ||
                        id == 17 || id == 34) {
                        if (i == 1) {
                            tex = 0x1F40001;
                            need = 0;
                        } else if (i == 2) {
                            tex = 0x1F40002;
                            need = 0;
                        } else if (i == 3) {
                            tex = 0x1F40003;
                            need = 0;
                        }
                    }
                    if (need) {
                        if (id == 0 || id == 1)
                            tex = 0x1F40006;
                        else if (id == 2)
                            tex = 0x1F4000B;
                        else if (id == 3)
                            tex = 0x1F4000A;
                        else if (id == 4)
                            tex = 0x1F40008;
                        else if (id == 5)
                            tex = 0x1F40007;
                        else if (id == 6)
                            tex = 0x1F4000C;
                        else if (id == 8)
                            tex = 0x1F40009;
                        else if (id == 19)
                            tex = 0x1F4000F;
                        else if (id == 20)
                            tex = 0x1F40010;
                        else if (id == 30)
                            tex = 0x1F400D0;
                        else if (id == 31)
                            tex = 0x1F400D1;
                    }
                    if (tex != -1) {
                        BattleHud_DrawSprite((float)cx, (float)y, 1.0f, 1.0f, 0.0f, (c.a << 24) | 0xFFFFFF, 0, 0, tex,
                            0, pri, true, true);
                        cx += step;
                    }
                    if (tex == 0x1F40001 || tex == 0x1F40002 || tex == 0x1F40003)
                        break;
                }
            }
        }
    }
}
