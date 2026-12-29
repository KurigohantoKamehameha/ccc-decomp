#include "game/battle.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/flag_funcs.h"
#include "game/selection_parts.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"
#include "game/hud_globals.h"
#include "game/chara_ids.h"

union Tint {
    unsigned int v;

    unsigned int Get() const { return v; }

    struct {
        unsigned char r, g, b, a;
    };
};

struct Flags {
    unsigned int w[3];
};

struct BattleUnitView : BattleUnit {
    bool Any(int k) const { return Cnt(k) > 0; }

    bool Is(unsigned int m) const { return (ailmentFlags & m) != 0; }

    int Cnt(int k) const;
};

struct Hid {
    unsigned char v[4];

    const unsigned char &Rf(int i) const { return v[i]; }

    unsigned char At(int i) const { return v[i]; }
};

struct BattleView : Battle {
    const unsigned char *Hd(int i) const { return &(*(Hid *)undying).v[i]; }

    const BattleSide &At(int i) const
    {
        const BattleSide *p = side;
        return p[i];
    }

    BattleUnitView *Get(int i) const { return (i < 0 || i >= 4) ? 0 : (BattleUnitView *)units[i]; }
};

struct Osc {
    float v, w;

    float Get() const
    {
        const Osc *o = this;
        return o->v;
    }

    int Val(int up, float lo, float hi) const;
};

struct S {
    Layout layout;
    char p60[0x6E0];
    int cmdPanelKind;
    char p744[0x88];
    bool blinkOn0, blinkOn1, blinkOn2, blinkOn3, blinkOn4;
    Osc blinkTimer0, blinkTimer2, blinkTimer4;
    int supportFlags;

    int Fade(int a) const
    {
        if (a == 0xFF)
            return blinkTimer2.Val(blinkOn2, 100.0f, 255.0f);
        return a;
    }
};

extern "C" {
void Layout_GetPartPos3(Layout *, int, Vec4 *);
Tint Layout_GetPartColorNamed(Layout *, const char *);
void BattleHud_DrawPercentBar(int origin, int y, unsigned int color, int texture, int right, int mode, int priority,
    unsigned int overlay, float percent, float change);
int BattleHud_DrawSprite(float x, float y, float sx, float sy, float angle, unsigned int color, int a, int b, int id,
    int layer, int priority, unsigned char right, unsigned char down);
void BattleHud_DrawStatusIcons(BattleHud *hud, int who);
void BattleHud_DrawUnitName(BattleUnitView *view, int which, int pri);
void BattleHud_DrawUnitPanel(void *sArg, int side);
void BattleHud_DrawNumber4(int, int, int, unsigned int, int, int, int);
int Layout_SetPartNamed(Layout *, const char *, int);
extern const char s_hp_no_pc[12], s_hp_no_enm[12], s_hp_gage_pc[12], s_hp_gage_enm[12], s_mp_no_pc[12],
    s_mp_gage_pc[12], s_extra_00[12], s_houg_icon_00[12], s_extra_01[12], s_houg_icon_01[12];
}

inline bool Get(const Flags *flags, int q, int r)
{
    return (flags->w[q] & (1 << r)) != 0;
}

inline bool K1(const BattleUnitView *unit, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&((Flags *)unit->effects)[n], q, r);
}

inline int BattleUnitView::Cnt(int k) const
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (K1(this, i, k))
            n++;
    return n;
}

inline void Part(Layout *layout, const char *n, Vec4 *p, Tint *tint)
{
    Layout_GetPartPos3(layout, Layout_FindPart(layout, (int)n), p);
    *tint = Layout_GetPartColorNamed(layout, n);
}

inline int Osc::Val(int up, float lo, float hi) const
{
    int r;
    if (up)
        r = (int)(Get() * (hi - lo) + lo);
    else
        r = (int)(Get() * (lo - hi) + hi);
    return r;
}

inline unsigned int Rgb(int a, unsigned int c)
{
    return (a << 24) | c;
}

inline int PZ(const S *s)
{
    return (s->supportFlags & 1) ? 14 : 12;
}

inline int Px(int side)
{
    int px = 446;
    if (side == 0)
        px = 2;
    return px;
}

inline void Ic(int x, int y, unsigned int c, int tex, int z)
{
    BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, c, 0, 0, tex, 0, z, 1, 1);
}

inline void Icon(int side, int a, int tex, int z)
{
    int px = 446;
    if (side == 0)
        px = 2;
    BattleHud_DrawSprite(px, 2.0f, 1.0f, 1.0f, 0.0f, (a << 24) | 0xFFFFFF, 0, 0, tex, 0, z, 1, 1);
}

void BattleHud_DrawUnitPanel(void *sArg, int side)
{
    S *s = (S *)sArg;
    BattleView *battle = ((BattleView *)Battle_Get());
    if (!battle)
        return;
    BattleUnitView *unit = battle->Get(side);
    BattleUnitView *v = unit;
    Actor *act = 0;
    if (v)
        act = v->actor;
    int z = PZ(s);
    if (unit)
        BattleHud_DrawUnitName(v, side, z);
    Vec4 pos;
    Tint c;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    c.v = 0;
    if (side == 0)
        Part(&s->layout, s_hp_no_pc, &pos, &c);
    else if (side == 1)
        Part(&s->layout, s_hp_no_enm, &pos, &c);
    int val = 0;
    int x = (int)pos.x;
    int y = (int)pos.y;
    unsigned int col = c.v;
    if (act)
        val = Chara_GetHp(act);
    if ((*(Hid *)battle->undying).At(side) || (side == 1 && (battle->flags & 0x400)))
        val = 10000;
    BattleHud_DrawNumber4(val, x, y, col, z, 0x1340016, 12);
    pos.x = pos.y = pos.z = 0.0f;
    c.v = 0;
    if (side == 0)
        Part(&s->layout, s_hp_gage_pc, &pos, &c);
    else if (side == 1)
        Part(&s->layout, s_hp_gage_enm, &pos, &c);
    int alpha;
    unsigned int white;
    float fx = pos.x;
    float fy = pos.y;
    alpha = c.a;
    white = (alpha << 24) | 0xFFFFFF;
    x = (int)fx;
    y = (int)fy;
    float pct = act ? Chara_GetHpPercent(act) : 0.0f;
    if ((*(Hid *)battle->undying).At(side) || (side == 1 && (battle->flags & 0x400)))
        pct = 100.0f;
    float sub = 0.0f;
    unsigned int glow = 0;
    if (alpha >= 0xFF) {
        if (unit && v->ailmentFlags != 0) {
            sub = pct;
            glow = Rgb(s->blinkTimer4.Val(s->blinkOn4, 128.0f, 255.0f) & 0xFF, 0xF868CB);
        } else if (pct <= 30.0f) {
            sub = pct;
            glow = Rgb(s->blinkTimer4.Val(s->blinkOn4, 128.0f, 200.0f) & 0xFF, 0x3C00FF);
        }
    }
    int tex = 0x1F40026;
    if (side == 1)
        tex = 0x1F400C2;
    BattleHud_DrawPercentBar(x, y, white, tex, side == 1, side == 1, z, glow, pct, sub);
    if (side == 0) {
        int hp;
        int m;
        if (act) {
            hp = Chara_GetMp(act);
            m = Chara_GetMpPercent(act);
        } else {
            hp = 0;
            m = 0;
        }
        int md = s->cmdPanelKind;
        float mp = m;
        if (md != 3)
            hp = BattleUnit_Mp(0);
        else
            g_HudMpDrain = 0.0f;
        Part(&s->layout, s_mp_no_pc, &pos, &c);
        x = (int)pos.x;
        y = (int)pos.y;
        float gz = g_HudMpDrain;
        if (gz != 0.0f && battle->At(0).mpUsed > 0)
            BattleHud_DrawNumber4(hp, x, y, *(unsigned int *)&c, z, 0x1340016, 12);
        else
            BattleHud_DrawNumber4(hp, x, y, *(unsigned int *)&c, z, 0x1340016, 12);
        Part(&s->layout, s_mp_gage_pc, &pos, &c);
        x = (int)pos.x;
        y = (int)pos.y;
        float gm = g_HudMpDrain;
        alpha = c.a;
        if (gm != 0.0f)
            BattleHud_DrawPercentBar(x, y, Rgb(alpha, 0xFFFFFF), 0x1F40027, side == 1, side == 1, z,
                Rgb(s->blinkTimer0.Val(s->blinkOn0, 128.0f, 255.0f) & 0xFF, 0xFF), mp, gm);
        else
            BattleHud_DrawPercentBar(x, y, Rgb(alpha, 0xFFFFFF), 0x1F40027, side == 1, side == 1, z, 0, mp, 0.0f);
    }
    if (Battle_CanUnitUseHougu(side)) {
        if (side == 0) {
            Layout_SetPartNamed(&s->layout, s_extra_00, 0x1F40023);
            Layout_SetPartNamed(&s->layout, s_houg_icon_00, 0x1F40033);
        } else if (side == 1) {
            Layout_SetPartNamed(&s->layout, s_extra_01, 0x1F40023);
            Layout_SetPartNamed(&s->layout, s_houg_icon_01, 0x1F40033);
        }
    } else {
        if (side == 0) {
            Layout_SetPartNamed(&s->layout, s_extra_00, -1);
            Layout_SetPartNamed(&s->layout, s_houg_icon_00, -1);
        } else if (side == 1) {
            Layout_SetPartNamed(&s->layout, s_extra_01, -1);
            Layout_SetPartNamed(&s->layout, s_houg_icon_01, -1);
        }
    }
    BattleHud_DrawStatusIcons((BattleHud *)s, side);
    int fade = s->Fade(alpha);
    if (unit && (v->kind == CHARA_ARCHER || v->kind == CHARA_ARCHER_3)) {
        int n = v->chargeLevel;
        if (n > 0) {
            int px = Px(side);
            int al = n < 6 ? alpha : fade;
            bool few = n < 6;
            if (n < 7) {
                Ic(px, 2, Rgb(al, 0xFFFFFF), 0x1F4008A, z);
                int tex = 0x1F40090;
                if (few)
                    tex = n + 0x1F4008B;
                Ic(px, 22, Rgb(al, 0xFFFFFF), tex, z);
            } else
                Ic(px, 2, Rgb(al, 0xFFFFFF), 0x1F4008B, z);
        }
    }
    if (unit && v->kind == CHARA_SABER && v->foe && ((BattleUnitView *)v->foe)->Any(0x19))
        Icon(side, fade, 0x1F400A6, z);
    if (unit && (v->kind == CHARA_CASTER || v->kind == CHARA_CASTER_3) && v->Any(0x1B))
        Icon(side, fade, 0x1F400A9, z);
    if (unit && v->foe && ((BattleUnitView *)v->foe)->Is(4) && v->foe->ailmentStacks >= 2)
        Icon(side, fade, 0x1F400AA, z);
    if (unit && v->foe && ((BattleUnitView *)v->foe)->Any(0x20))
        Icon(side, fade, 0x1F400D2, z);
}
