#include "game/unsized.h"
#include "game/force_inline.h"
#include "game/battle_hud.h"
#include "game/battle_param.h"
#include "game/layout_funcs.h"
#include "game/mob.h"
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

inline unsigned int Get(const LayoutColor *color)
{
    return color->word;
}

struct Flags {
    unsigned int w[3];
};

struct Hid {
    unsigned char v[4];

    const unsigned char &Rf(int i) const { return v[i]; }

    unsigned char At(int i) const { return v[i]; }
};

struct Osc {
    float v, w;

    float Get() const
    {
        const Osc *o = this;
        return o->v;
    }

    inline int Val(int up, float lo, float hi) const;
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
void BattleHud_DrawPercentBar(int origin, int y, unsigned int color, int texture, int right, int mode, int priority,
    unsigned int overlay, float percent, float change);
int BattleHud_DrawSprite(float x, float y, float sx, float sy, float angle, unsigned int color, int a, int b, int id,
    int layer, int priority, unsigned char right, unsigned char down);
void BattleHud_DrawStatusIcons(BattleHud *hud, int who);
void BattleHud_DrawUnitName(BattleUnit *view, int which, int pri);
void BattleHud_DrawUnitPanel(void *sArg, int side);
#ifdef CCC_BIG_ENDIAN
void BattleHud_DrawNumber4(int, int, int, LayoutColor, int, int, int);
#else
void BattleHud_DrawNumber4(int, int, int, unsigned int, int, int, int);
#endif
extern const char s_hp_no_pc[UNSIZED], s_hp_no_enm[UNSIZED], s_hp_gage_pc[UNSIZED], s_hp_gage_enm[UNSIZED],
    s_mp_no_pc[UNSIZED], s_mp_gage_pc[UNSIZED], s_extra_00[UNSIZED], s_houg_icon_00[UNSIZED], s_extra_01[UNSIZED],
    s_houg_icon_01[UNSIZED];
}

#ifdef CCC_BIG_ENDIAN
// PowerPC passes a union in another way than a number.
static inline void BattleHud_DrawNumber4(int value, int x, int y, unsigned int rgba, int priority, int base, int step)
{
    LayoutColor color;
    color.word = rgba;
    BattleHud_DrawNumber4(value, x, y, color, priority, base, step);
}
#endif

inline bool Get(const Flags *flags, int q, int r)
{
    return (flags->w[q] & (1 << r)) != 0;
}

inline bool HasEffectFlag(const BattleUnit *unit, int group, int flag)
{
    int word, bit;
    Flag_Split(flag, &word, &bit);
    return Get(&((Flags *)unit->effects)[group], word, bit);
}

inline int CountEffect(const BattleUnit *unit, int flag)
{
    int count = 0;
    for (int i = 0; i < 7; i++)
        if (HasEffectFlag(unit, i, flag))
            count++;
    return count;
}

inline bool Any(const BattleUnit *unit, int flag)
{
    return CountEffect(unit, flag) > 0;
}

inline void Part(Layout *layout, const char *n, Vec4 *position, LayoutColor *tint)
{
    Layout_GetPartPos3(layout, Layout_FindPart(layout, n), position);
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

inline unsigned int WithAlpha(int alpha, unsigned int rgb)
{
    return (alpha << 24) | rgb;
}

inline int PanelPriority(const S *s)
{
    return (s->supportFlags & HUD_SUPPORT_OPEN) ? 14 : 12;
}

inline int Px(int side)
{
    int px = 446;
    if (side == 0)
        px = 2;
    return px;
}

inline void DrawPanelIcon(int x, int y, unsigned int color, int texture, int priority)
{
    BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, texture, 0, priority, 1, 1);
}

inline void Icon(int side, int a, int tex, int z)
{
    int px = 446;
    if (side == 0)
        px = 2;
    BattleHud_DrawSprite(px, 2.0f, 1.0f, 1.0f, 0.0f, (a << 24) | 0xFFFFFF, 0, 0, tex, 0, z, 1, 1);
}

static inline void SetHouguIcons(int side, S *s)
{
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
}

static inline void DrawChargeIcons(int side, BattleUnit *owner, int priority, int alpha, int fade)
{
    int chargeLevel = owner->chargeLevel;
    if (chargeLevel > 0) {
        int x = Px(side);
        int levelAlpha = chargeLevel < 6 ? alpha : fade;
        bool few = chargeLevel < 6;
        if (chargeLevel < 7) {
            DrawPanelIcon(x, 2, WithAlpha(levelAlpha, 0xFFFFFF), 0x1F4008A, priority);
            int image = 0x1F40090;
            if (few)
                image = chargeLevel + 0x1F4008B;
            DrawPanelIcon(x, 22, WithAlpha(levelAlpha, 0xFFFFFF), image, priority);
        } else
            DrawPanelIcon(x, 2, WithAlpha(levelAlpha, 0xFFFFFF), 0x1F4008B, priority);
    }
}

FORCE_INLINE void DrawUnitIcons(int side, S *s, BattleUnit *unit, BattleUnit *owner, int priority, int alpha)
{
    SetHouguIcons(side, s);
    BattleHud_DrawStatusIcons((BattleHud *)s, side);
    int fade = s->Fade(alpha);
    if (unit && (owner->kind == CHARA_ARCHER || owner->kind == CHARA_ARCHER_3)) {
        DrawChargeIcons(side, owner, priority, alpha, fade);
    }
    if (unit && owner->kind == CHARA_SABER && owner->foe && Any(owner->foe, 0x19))
        Icon(side, fade, 0x1F400A6, priority);
    if (unit && (owner->kind == CHARA_CASTER || owner->kind == CHARA_CASTER_3) && Any(owner, 0x1B))
        Icon(side, fade, 0x1F400A9, priority);
    if (unit && owner->foe && owner->foe->HasAilment(4) && owner->foe->ailmentStacks >= 2)
        Icon(side, fade, 0x1F400AA, priority);
    if (unit && owner->foe && Any(owner->foe, 0x20))
        Icon(side, fade, 0x1F400D2, priority);
}

void BattleHud_DrawUnitPanel(void *sArg, int side)
{
    S *s = (S *)sArg;
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    BattleUnit *unit = battle->unitArray.At(side);
    BattleUnit *owner = unit;
    Actor *actor = 0;
    if (owner)
        actor = owner->actor;
    int z = PanelPriority(s);
    if (unit)
        BattleHud_DrawUnitName(owner, side, z);
    Vec4 pos;
    LayoutColor color;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    color.word = 0;
    if (side == 0)
        Part(&s->layout, s_hp_no_pc, &pos, &color);
    else if (side == 1)
        Part(&s->layout, s_hp_no_enm, &pos, &color);
    int val = 0;
    int x = (int)pos.x;
    int y = (int)pos.y;
    unsigned int numberColor = color.word;
    if (actor)
        val = Chara_GetHp(actor);
    if ((*(Hid *)battle->undying).At(side) || (side == 1 && (battle->flags & BATTLE_ENEMY_UNDYING)))
        val = 10000;
    BattleHud_DrawNumber4(val, x, y, numberColor, z, 0x1340016, 12);
    pos.x = pos.y = pos.z = 0.0f;
    color.word = 0;
    if (side == 0)
        Part(&s->layout, s_hp_gage_pc, &pos, &color);
    else if (side == 1)
        Part(&s->layout, s_hp_gage_enm, &pos, &color);
    int alpha;
    unsigned int white;
    float barX = pos.x;
    float barY = pos.y;
    alpha = color.a;
    white = (alpha << 24) | 0xFFFFFF;
    x = (int)barX;
    y = (int)barY;
    float hpPercent = actor ? Chara_GetHpPercent(actor) : 0.0f;
    if ((*(Hid *)battle->undying).At(side) || (side == 1 && (battle->flags & BATTLE_ENEMY_UNDYING)))
        hpPercent = 100.0f;
    float glowPercent = 0.0f;
    unsigned int glow = 0;
    if (alpha >= 0xFF) {
        if (unit && owner->ailmentFlags != 0) {
            glowPercent = hpPercent;
            glow = WithAlpha(s->blinkTimer4.Val(s->blinkOn4, 128.0f, 255.0f) & 0xFF, 0xF868CB);
        } else if (hpPercent <= 30.0f) {
            glowPercent = hpPercent;
            glow = WithAlpha(s->blinkTimer4.Val(s->blinkOn4, 128.0f, 200.0f) & 0xFF, 0x3C00FF);
        }
    }
    int barImage = 0x1F40026;
    if (side == 1)
        barImage = 0x1F400C2;
    BattleHud_DrawPercentBar(x, y, white, barImage, side == 1, side == 1, z, glow, hpPercent, glowPercent);
    if (side == 0) {
        int hp;
        int percent;
        if (actor) {
            hp = Chara_GetMp(actor);
            percent = Chara_GetMpPercent(actor);
        } else {
            hp = 0;
            percent = 0;
        }
        int cmdPanelKind = s->cmdPanelKind;
        float mp = percent;
        if (cmdPanelKind != 3)
            hp = BattleUnit_Mp(0);
        else
            g_HudMpDrain = 0.0f;
        Part(&s->layout, s_mp_no_pc, &pos, &color);
        x = (int)pos.x;
        y = (int)pos.y;
        float drain = g_HudMpDrain;
        if (drain != 0.0f && battle->Side(0).mpUsed > 0)
            BattleHud_DrawNumber4(hp, x, y, *(unsigned int *)&color, z, 0x1340016, 12);
        else
            BattleHud_DrawNumber4(hp, x, y, *(unsigned int *)&color, z, 0x1340016, 12);
        Part(&s->layout, s_mp_gage_pc, &pos, &color);
        x = (int)pos.x;
        y = (int)pos.y;
        float barDrain = g_HudMpDrain;
        alpha = color.a;
        if (barDrain != 0.0f)
            BattleHud_DrawPercentBar(x, y, WithAlpha(alpha, 0xFFFFFF), 0x1F40027, side == 1, side == 1, z,
                WithAlpha(s->blinkTimer0.Val(s->blinkOn0, 128.0f, 255.0f) & 0xFF, 0xFF), mp, barDrain);
        else
            BattleHud_DrawPercentBar(x, y, WithAlpha(alpha, 0xFFFFFF), 0x1F40027, side == 1, side == 1, z, 0, mp, 0.0f);
    }
    DrawUnitIcons(side, s, unit, owner, z, alpha);
}
