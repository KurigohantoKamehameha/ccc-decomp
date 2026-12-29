#include "game/battle_hud.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_digits.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_hud_globals.h"
#include "game/battle_side_funcs.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/cha_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chunk_funcs.h"
#include "game/digits_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera.h"
#include "game/gfx_funcs.h"
#include "game/hud_globals.h"
#include "game/item_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/master_funcs.h"
#include "game/mob.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/skill_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/types.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern int g_BattleListFlags;
extern const int g_HitIconImages[18];
Vec2A BattleHud_GetMarkerPos(BattleHud *, HudMarker *);
extern int g_BattleHelpValue;
extern int HudText_Clear(void *);
extern int HudText_Set(void *, int, int);
void Layout_ReadPartPosColor(void *, int, Pos3W *, Color *);
extern const int g_BattleHudDigitImages[10];
extern int D_08A286AC;
extern const int g_BattleLogAlpha[5];
extern const float g_BattleLogScale[5];
extern const int g_StatusIconEffects[20];
extern char s_fmt_s_2[1], s_fmt_d[1], s_fmt_s_2[], s_damage_pc[], s_damage_enm[], s_log_pc_bg[], s_log_enm_bg[];
extern const char s_icon[1], s_list_font[1], s_list_no_00[1], s_stock[1], s_battle_interface_result_00_txb[1],
    s_battle_interface_result_all_00_dat[1], s_cmd_pc_00[1], s_cmd_enm_00[1], s_name_02[1], s_btl_name_00[1],
    s_btl_name_01[1], s_act_no_00[1], s_turn_no_00[1], s_turn_no_01[1], s_turn_name[1],
    s_battle_interface_vs_btl_vs_dat[1], s_battle_interface_vs_btl_vs_mob[1], s_battle_interface_vs_btl_vs_txb[1],
    s_shar_32x32_00[1], s_name_00[1], s_name_01[1], s_tarot01_00[1], s_tarot01_01[1], s_tarot01_02[1], s_chain_pc[1],
    s_chain_no_pc[1], s_chain_enm[1], s_chain_no_enm[1], s_cmd_pc_01[1], s_cmd_enm_01[1], s_bst_font_pc[1],
    s_bst_icon_pc[1], s_bst_font_enm[1], s_bst_icon_enm[1], s_bst_icon_00[1], s_bst_icon_01[1], s_mp[1], s_master_2[1],
    s_mst_mp[1], s_mst_mpgage[1];
}

struct BattleVertex {
    float u, v;
    unsigned color;
    float x, y, z;
};

void BattleHud_DrawImageRect(unsigned int color, int texture, int, int mode, int priority, float x, float y,
    float width, float height, float u, float v)
{
    BattleVertex quad[4];
    memset(quad, 0, sizeof(quad));
    quad[0].x = x;
    quad[0].y = y;
    quad[0].z = 0.0f;
    quad[0].u = u;
    quad[0].v = v;
    quad[1].x = x + width;
    quad[1].y = y;
    quad[1].z = 0.0f;
    quad[1].u = u + width;
    quad[1].v = v;
    quad[2].x = x;
    quad[2].y = y + height;
    quad[2].z = 0.0f;
    quad[2].u = u;
    quad[2].v = v + height;
    quad[3].x = x + width;
    quad[3].y = y + height;
    quad[3].z = 0.0f;
    quad[3].u = u + width;
    quad[3].v = v + height;
    for (int i = 0; i < 4; ++i)
        quad[i].color = color;
    Gfx_DrawPoly((TexColorVertex *)quad, 0.0f, 0.0f, 0, mode, texture, 0, priority);
}

void BattleHud_DrawNumber4(int value, int origin, int y, LayoutColor input, int priority, int base, int spacing)
{
    int x = (int)((unsigned)origin - 3u * spacing);
    unsigned color = input.word;
    if (value >= 10000) {
        for (int i = 0; i < 4; ++i) {
            BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x1F40056, 0, priority, 1, 1);
            x = (int)((unsigned)x + spacing);
        }
        return;
    }
    value = ClampDisplayValue(value, 0, 9999);
    int digits[4];
    unsigned char visible[4];
    for (int i = 0; i < 4; ++i) {
        digits[i] = 0;
        visible[i] = 0;
    }
    Digits_Split4(value, digits);
    for (int i = 0; i < 4; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0)
                show = 1;
        } else if (i == 3) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        LayoutColor tint;
        tint.word = color;
        if (!show) {
            tint.a = (unsigned char)((float)tint.a / 255.0f * 150.0f);
        }
        BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, tint.word, 0, 0, sprite, 0, priority, 1, 1);
        visible[i] = show;
        x = (int)((unsigned)x + spacing);
    }
}

void BattleHud_DrawPercentBar(int origin, int y, unsigned int color, int texture, int right, int mode, int priority,
    unsigned int overlay, float percent, float change)
{
    int x = origin;
    int height = 5;
    int maxWidth = 86;
    int width = (int)(percent / 100.0f * maxWidth);
    if (right == 1) {
        int shift = maxWidth - width;
        x = (unsigned)x + shift;
    }
    BattleHud_DrawImageRect(color, texture, 0, mode, priority, x, y, width, height, 0.0f, 0.0f);
    if (change <= 0.0f)
        return;
    BattleHud_FillRect(
        overlay, -1, 0, priority, (int)((unsigned)x + width), y, (int)(0u - (int)(change / 100.0f * maxWidth)), height);
}

int BattleHud_CountSupport(int k)
{
    int r = 0;
    switch (k) {
    case 2:
        r = Item_CountOwnedInCategory(0);
        break;
    case 1: {
        Battle *battle = Battle_Get();
        if (battle && Battle_UnitAt(battle->units, 2))
            r = Master_CountEquipSkills(Battle_UnitAt(battle->units, 2)->actor, 0);
        break;
    }
    case 0:
        r = Battle_CountUnitSkills(0);
        break;
    }
    return r;
}

int BattleHud_GetHelpKind(void)
{
    switch (g_BattleHelpImage) {
    case 0x1F40095:
        return 0;
    case 0x1F40098:
        return 1;
    case 0x1F40097:
        return 2;
    case 0x1F40093:
        return 3;
    case 0x1F40099:
        return 4;
    case 0x1F40094:
        return 5;
    case 0x1F400A5:
        return 6;
    }
    return 7;
}

inline bool Held(Pad *p, int i)
{
    return p->btn[i].pressed == 0 || p->btn[i].pressed == 1;
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline void Touch()
{
    g_BattleHelpVisible = 0;
    g_BattleListFlags |= 1;
}

inline void Play2(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_UpdateListCursor(void *s, int *cur, int *top)
{
    int n = BattleHud_CountSupport((int)s);
    int rows = Min(n, 6);
    if (n > 0) {
        int old = *cur;
        if (!Held(&g_Pad, 2) && !Held(&g_Pad, 4))
            g_BattleListFlags &= ~1;
        if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, 2)) {
            --*cur;
            if (*cur < 0) {
                if (g_BattleListFlags & 1) {
                    *top = 0;
                    *cur = 0;
                } else {
                    *cur = n - 1;
                    *top = rows - 1;
                }
            } else {
                --*top;
                if (*cur <= 0) {
                    *top = 0;
                    *cur = 0;
                } else
                    *top = *top < 1 ? 1 : *top;
            }
            Touch();
        } else if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, 4)) {
            ++*cur;
            if (*cur >= n) {
                if (g_BattleListFlags & 1) {
                    *cur = n - 1;
                    *top = rows - 1;
                } else {
                    *top = 0;
                    *cur = 0;
                }
            } else {
                ++*top;
                if (*cur >= n - 1) {
                    *cur = n - 1;
                    *top = rows - 1;
                } else if (*top >= rows - 1)
                    *top = rows - 2;
            }
            Touch();
        }
        if (*cur != old)
            Play2(2, 1);
    }
}

void BattleHud_DrawFourDigits(int value, int origin, int y, unsigned int color, int priority)
{
    value = ClampDisplayValue(value, 0, 9999);
    int digits[4] = {0};
    unsigned char visible[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        digits[i] = 0;
        visible[i] = 0;
    }
    Digits_Split4(value, digits);
    int base = 0x1340016;
    int x = origin - 33;
    for (int i = 0; i < 4; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0)
                show = 1;
        } else if (i == 3) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        if (show)
            BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, priority, 1, 1);
        visible[i] = show;
        x += 11;
    }
}

void BattleHud_DrawSkillRow(int iconX, int iconY, int nameX, int nameY, int costX, int costY, int skill,
    unsigned int color, int row, Actor *actor, unsigned char selected, unsigned int iconColor)
{
    int icon = Skill_GetIcon(skill);
    int offset = row * 21;
    BattleHud_DrawSprite(iconX, iconY + offset, 1.0f, 1.0f, 0.0f, iconColor, 0, 0, icon, 0, 15, 1, 1);
    Text_Draw(nameX, nameY + offset + 8, 15, 15, (const char *)ChaData_Text0(skill), 16, color, 1.0f, 1.0f, 0, 0x200000,
        0, 15, 0, 0);
    int cost = Skill_GetMpCost(skill, actor, 0);
    BattleHud_DrawFourDigits(cost, costX, costY + offset, color, 15);
    if (selected) {
        g_BattleHelpVisible = 1;
        char *buffer = g_BattleHelpText;
        g_BattleHelpMode = 2;
        sprintf(buffer, s_fmt_s_2, ChaData_Text4(skill));
    }
}

struct Item {
    char pad0[8];
    char name[0x5C];
    char desc[4];
};

void BattleHud_DrawItemRow(int iconX, int iconY, int nameX, int nameY, int numX, int numY, int markX, int markY,
    Item *item, int row, bool selected, int number, int color, int iconColor)
{
    int sprite = 0x1340006;
    BattleHud_DrawSprite(iconX, iconY + row * 21, 1.0f, 1.0f, 0.0f, iconColor, 0, 0, sprite, 0, 15, 1, 1);
    Text_Draw(nameX, nameY + row * 21 + 8, 15, 15, item->name, 0, color, 1.0f, 1.0f, 0, 0x200000, 0, 15, 0, 0);
    sprite = 0x1340044;
    BattleHud_DrawSprite(markX, markY + row * 21, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 15, 1, 1);
    for (int i = 0; i < 2; ++i) {
        if (i != 0 || number >= 10) {
            int digit;
            if (i == 0)
                digit = number / 10;
            else
                digit = number % 10;
            sprite = 0x1340016 + digit;
            BattleHud_DrawSprite(numX + i * 11, numY + row * 21, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 15, 1, 1);
        }
    }
    if (selected) {
        g_BattleHelpVisible = 1;
        char *buffer = g_BattleHelpText;
        g_BattleHelpMode = 2;
        sprintf(buffer, s_fmt_s_2, item->desc);
    }
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void BattleHud_ClampPos(int *x, int *y)
{
    *x = Clamp<int>(*x, -179, 179);
    *y = Clamp<int>(*y, -124, 124);
}

void BattleHud_SetNumber(Layout *display, int value, int base)
{
    int digits[5];
    unsigned char visible[5];
    for (int i = 0; i < 5; ++i) {
        digits[i] = 0;
        visible[i] = 0;
    }
    Digits_Split5(value, digits);
    for (int i = 0; i < 5; ++i) {
        int show = 0;
        if (i == 0) {
            if (digits[i] > 0)
                show = 1;
        } else if (i == 4) {
            show = 1;
        } else if (digits[i] > 0 || visible[i - 1]) {
            show = 1;
        }
        if (show) {
            int sprite = base + digits[i];
            visible[i] = 1;
            Layout_ShowPart(display, (int)(void *)(4 - i), 1);
            Layout_SetPart(display, 4 - i, sprite);
        } else {
            Layout_ShowPart(display, (int)(void *)(4 - i), 0);
        }
    }
}

void BattleHud_SetHitIcons(Layout *layout, unsigned int mask)
{
    int shown = 0;
    Layout_ShowPart(layout, (int)(void *)(5), 0);
    Layout_ShowPart(layout, (int)(void *)(6), 0);
    for (int i = 0; i < 18; ++i) {
        if (mask & (1u << i)) {
            int icon = g_HitIconImages[i];
            if (icon != -1) {
                int part = shown + 5;
                int image = icon;
                Layout_SetPart(layout, part, image);
                Layout_ShowPart(layout, (int)(void *)(part), 1);
                if (++shown >= 2)
                    break;
            }
        }
    }
}

void BattleHud_DrawFiveDigits(int value, int origin, int y, unsigned int color, bool prefix)
{
    value = ClampDisplayValue(value, 0, 99999);
    int digits[5] = {0};
    unsigned char visible[5] = {0, 0, 0, 0, 0};
    Digits_Split5(value, digits);
    int base = 0x1340016;
    int x = origin - 48;
    if (prefix)
        BattleHud_DrawSprite(x - 16, y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x134002D, 0, 13, 1, 1);
    for (int i = 0; i < 5; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0)
                show = 1;
        } else if (i == 4) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        if (show)
            BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 13, 1, 1);
        visible[i] = show;
        x += 12;
    }
}

void BattleHud_DrawSevenDigits(int value, int origin, int y, unsigned int color, bool prefix)
{
    value = ClampDisplayValue(value, 0, 9999999);
    int digits[7] = {0};
    unsigned char visible[7] = {0, 0, 0, 0, 0, 0, 0};
    Digits_Split7(value, digits);
    int base = 0x1340016;
    int x = origin - 66;
    if (prefix)
        BattleHud_DrawSprite(x - 16, y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x134002D, 0, 13, 1, 1);
    for (int i = 0; i < 7; ++i) {
        int show = 0;
        int digit = digits[i];
        if (i == 0) {
            if (digit > 0)
                show = 1;
        } else if (i == 6) {
            show = 1;
        } else if (digit > 0 || visible[i - 1]) {
            show = 1;
        }
        int sprite = base + digit;
        if (show)
            BattleHud_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 13, 1, 1);
        visible[i] = show;
        x += 11;
    }
}

struct BattleSideView : BattleSide {
    int Count() const
    {
        int n = 0;
        for (int i = 0; i < 6; i++)
            if (!used[i])
                n++;
        return n;
    }
};

void BattleHud_OpenCmdPanel(BattleHud *hud, int kind, unsigned char restart, unsigned char skip, unsigned char on)
{
    Battle *battle = Battle_Get();
    if (battle) {
        hud->helpVisible = 0;
        hud->cmdPanelShown = !on;
        if (kind == 0 || kind == 1 || kind == 4) {
            BattleSideView *sd = (BattleSideView *)battle->side;
            hud->foeCmdCount = sd[1].Count();
            hud->revealIndex = -1;
            for (int i = 0; i < 6; i++)
                hud->revealFrames[i] = 0;
            hud->revealing = hud->foeCmdCount > 0;
            if (!hud->revealing && !hud->cmdPanelShown) {
                hud->cmdPanelShown = 1;
                Battle_PlayTurnVoice(battle);
            }
        }
        if (kind == 4) {
            hud->helpVisible = 1;
            return;
        }
        hud->cmdPanelKind = kind;
        switch (kind) {
        case -1:
            hud->cmdPanelVisible = 0;
            break;
        case 0:
            Layout_PlayMotion((Layout *)hud, 5, restart, skip);
            break;
        case 1:
            Layout_PlayMotion((Layout *)hud, 8, restart, skip);
            break;
        case 2:
            Layout_PlayMotion((Layout *)hud, 2, restart, skip);
            if (skip)
                Layout_Update((Layout *)hud);
            break;
        case 3:
            Layout_PlayMotion((Layout *)hud, 3, restart, skip);
            hud->cmdPanelOpen = 1;
            break;
        }
        hud->cmdPanelVisible = 1;
        hud->helpVisible = 1;
    }
}

unsigned char BattleHud_IsCmdPanelReady(BattleHud *hud)
{
    int status = hud->cmdPanelKind;
    if (status == 0 || status == 1) {
        struct {
            BattleHud *hud;
            int ready;
        } volatile saved;

        saved.hud = hud;
        int initial = 0;
        saved.ready = initial;
        int complete = Layout_IsMotionStop((Layout *)hud);
        hud = saved.hud;
        status = saved.ready;
        if (complete && !hud->revealing) {
            status = 1;
        }
        return (unsigned char)status;
    }
    return 1;
}

typedef struct S1 S1;

struct S1 {
    char pad0[0x740];
    int cmdPanelKind;
};

inline int inline_fn(S1 *arg0)
{
    return arg0->cmdPanelKind;
}

int BattleHud_IsCmdPanelDone(BattleHudView *p0)
{
    int new_var;
    volatile char pad;
    new_var = 0x3;
    if (inline_fn((S1 *)p0) != new_var) {
        return 0;
    }
    int result = Layout_IsMotionStop((Layout *)p0);
    if (result == 0) {
        return 0;
    }
    return 0x1;
}

struct BarData {
    int a, b, c, d;
    float e, f, g, h, i, j;
    int k, l, m, n, o, p;
};

struct Bar;

struct Bar : BarData {
    ~Bar() { ScrollBarState_Dtor(this, 2); }

    Bar() {}

    void Set(const BarData *p)
    {
        BarData r;
        ScrollBarState_Assign(&r, p);
        *(BarData *)this = r;
    }

    Bar(const BarData &o) { *(BarData *)this = o; }
};

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_OpenSupport(BattleHud *hud, bool on)
{
    if (on) {
        Layout_PlayMotion(&hud->supportLayout, 6, 1, 0);
        hud->supportFlags |= 1;
        Play(0x1E, 1);
        int n = BattleHud_CountSupport(0);
        ScrollBar_SetupEx((ScrollBar *)((BarData *)hud->scrollBar), 126.0f, n * 21, 0xFF92C928, 0xFF293E00, n, 0, 14);
        BarData t, r;
        ScrollBarState_Assign(&r, (BarData *)hud->scrollBar);
        t = r;
        *(BarData *)hud->scrollStates = t;
        ScrollBarState_Dtor(&t, 2);
        hud->supportKind = 0;
    } else {
        hud->supportFlags &= ~1;
        g_BattleHelpVisible = 0;
        if (g_SupportOpenHeld) {
            Battle *battle = Battle_Get();
            if (battle) {
                int i = battle->actionIdx - 1;
                hud->supportMarks[i].on = 1;
                hud->supportMarks[i].time = 0;
            }
        }
        g_SupportOpenHeld = 0;
        hud->supportKind = 0;
    }
    for (int i = 0; i < 3; i++) {
        hud->supportRow[i] = 0;
        hud->supportCursor[i] = 0;
    }
    hud->supportSkillSlot = 0;
    hud->blinkOn[0] = 0;
    hud->blinkTimer[0] = 0;
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void BattleHud_ShowDamage(BattleHud *hud, int idx, int value, int x, int y, int z, unsigned int flags)
{
    Battle *battle = 0;
    battle = Battle_Get();
    if (battle) {
        bool show = value >= 0;
        int zn = Clamp(value, 0, 99999);
        int one = 1;
        bool side = idx != 0 && idx != 2;
        Layout *layout = hud->damageLayouts + side;
        Layout_PlayMotion(layout, 0, 1, 0);
        hud->damageMarkers[side].on = one;
        BattleUnit *unit = At(battle->units, idx);
        hud->damageMarkers[side].unit = unit->foe->side;
        hud->damageMarkers[side].x = x;
        hud->damageMarkers[side].y = y;
        hud->damageMarkers[side].z = z;
        hud->damageMarkers[side].value = zn;
        char buf[0x24];
        hud->damageMarkers[side].digits = sprintf(buf, s_fmt_d, zn);
        Vec2A q = BattleHud_GetMarkerPos(hud, side + hud->damageMarkers);
        layout->pos = q;
        if (show) {
            int c = 0x1090002;
            if (flags & 0x20000)
                c = 0x1090021;
            BattleHud_SetNumber(layout, zn, c);
        } else {
            for (int i = 0; i < 5; ++i)
                Layout_ShowPart(layout, 4 - i, 0);
        }
        flags &= ~0x20000;
        BattleHud_SetHitIcons(layout, flags);
    }
}

struct Arg {
    int v[7];
};

extern "C" {
void BattleHud_StartResult(BattleHud *hud, Arg arg)
{
    BattleHud_OpenCmdPanel(hud, -1, 1, 0, 1);
    hud->helpVisible = 0;
    hud->cmdPanelVisible = 0;
    hud->resultVisible = 1;
    hud->resultSkipped = 0;
    *(Arg *)&hud->resultLevel = arg;
    hud->resultState = 0;
    hud->resultPage = 0;
    *((char *)hud + 0x7CC) = 0;
    *(float *)((char *)hud + 0x7D4) = 0;
    for (int i = 0; i < 2; i++) {
        hud->recoveryMarkers[i].on = 0;
        hud->damageMarkers[i].on = 0;
    }
    g_Save.totalExp += hud->resultExp;
    Pad_Clear((PadRepeat *)&g_Pad);
    hud->resultFrame = 0;
    g_ResultHasMoney = hud->resultMoney > 0;
    hud->prevLevel = hud->resultLevel;
    Battle *battle = Battle_Get();
    if (!battle) {
        BattleUnit **units = battle->units;
        hud->prevMasterMaxMp = Chara_GetMaxMp(units[2]->actor);
        hud->prevMaxHp = Chara_GetMaxHp(units[0]->actor);
        hud->prevMaxMp = Chara_GetMaxMp(units[0]->actor);
    }
    hud->oldParamPoints = g_Save.paramPoints;
    int w = -1;
    if (hud->dropCategory != -1 && hud->dropItem != -1)
        w = 0;
    g_ResultPhase = w;
    if (g_ResultSe != -1) {
        Sound_ReleaseSe((int)g_Sound, g_ResultSe, 5);
        g_ResultSe = -1;
    }
    FadeRect_FadeIn((FadeRect *)((char *)hud + 0x580));
}
}

typedef struct G64 {
    char p[0x54];
    int pressed9;
    char p58[4];
    int pressed10;
} G64;

inline bool IsZero(int v)
{
    return v == 0;
}

int BattleHud_UpdateResultEnd(BattleHud *hud)
{
    if (hud->resultState == 4) {
        G64 *g = ((G64 *)&g_Pad);
        if (IsZero(g->pressed9) || IsZero(g->pressed10)) {
            int on = 1;
            Sound_PlaySeIndex((Sound *)g_Sound, 4, on, 0, 0x7F, 0x40);
            return 1;
        }
    } else if (hud->resultState == 5 && hud->resultPage != 1) {
        Battle *battle = Battle_Get();
        if (battle)
            battle->flags |= 0x8000;
        hud->resultPage = 1;
    }
    return 0;
}

void BattleHud_ShowEven(BattleHud *hud)
{
    hud->evenVisible = 1;
    Layout_PlayMotion(&hud->evenLayout, 1, 1, 0);
    Layout_Update(&hud->evenLayout);
}

void BattleHud_ShowExtraAttack(BattleHud *hud)
{
    hud->evenVisible = 2;
    Layout_PlayMotion(&hud->evenLayout, 0x15, 1, 0);
    Layout_Update(&hud->evenLayout);
}

inline void On(HudMarker &m)
{
    m.on = 1;
}

void BattleHud_ShowRecovery(BattleHud *hud, int idx, int cur, int max, int x, int y, int z, int show)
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
        Layout *layout = &hud->recoveryLayouts[side];
        Layout_PlayMotion(layout, 4, 1, 0);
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
        layout->pos = q;
        if (valid)
            BattleHud_SetNumber(layout, value, col);
        else
            for (int j = 0; j < 5; j++)
                Layout_ShowPart(layout, 4 - j, 0);
        BattleHud_SetHitIcons(layout, show);
    }
}

void BattleHud_ProjectBone(int unused, BattleUnit *battleUnit, int kind, int x, int y, Vec3W *out)
{
    Vec3W scratch, pos, center;
    BattleUnit_GetBonePos(battleUnit, (Vec3 *)&pos, kind, &scratch);
    Camera_Project(&g_Camera->camera, (Vec3 *)&pos, (Vec3 *)&pos);
    pos.x += (float)x;
    pos.y += (float)y;
    center.x = 240.0f;
    center.y = 136.0f;
    center.z = 0.0f;
    pos.x -= center.x;
    pos.y -= center.y;
    *out = pos;
}

void BattleHud_SetHelpText(BattleHud *battleHud, int p1, void *arg2)
{
    if (p1 != 0) {
        g_BattleHelpVisible = 1;
        g_BattleHelpMode = 0;
        sprintf((char *)(&g_BattleHelpText), (const char *)(&s_fmt_s_2), p1);
        return;
    }
    g_BattleHelpVisible = 0;
}

void BattleHud_RequestVs(BattleHud *hud)
{
    BattleEffect_RequestVs();
}

void BattleHud_ReleaseVs(BattleHud *hud)
{
    Layout_Release(&hud->vsLayout);
    TexBank_Free(0x1F8);
    ResTable_Remove(0x7D2);
    LayoutRes_Unload(0x7DA);
    BattleEffect_ReleaseVs();
    hud->vsStep = -1;
}

void BattleHud_UpdateVs(BattleHud *hud)
{
    if (hud->vsStep != -1) {
        Layout_Update((Layout *)(void *)((char *)&hud->vsLayout));
    }
}

void BattleHud_DrawVs(BattleHud *hud)
{
    if (hud->vsStep != -1) {
        Layout_Draw((Layout *)(void *)((char *)&hud->vsLayout));
    }
}

int BattleHud_IsVsDone(BattleHud *hud)
{
    int var_v0;

    var_v0 = 1;
    if (hud->vsStep != -1) {
        var_v0 = Layout_IsMotionStop((Layout *)(void *)((char *)&hud->vsLayout)) != 0;
    }
    return var_v0;
}

void BattleHud_PlayVs(BattleHud *hud, int vsStep)
{
    int temp_a0;
    int temp_v0;

    temp_v0 = (int)Battle_Get();
    if ((temp_v0 != 0) && ((temp_a0 = (*(int *)((char *)temp_v0 + 0x400)), (temp_a0 == 0)) || (temp_a0 == 4) ||
                              (temp_a0 == 5) || (temp_a0 == 7) || (temp_a0 == 8) || (temp_a0 == 0xA))) {
        hud->vsStep = vsStep;
        if (vsStep != -1) {
            Layout_PlayMotion((Layout *)(void *)((char *)&hud->vsLayout), vsStep, 1, 0);
        }
    }
}

inline int Lim(int v)
{
    return Clamp<int>(v, 0, 99999);
}

void BattleHud_ShowActionHelp(BattleHud *self, BattleUnit *unit)
{
    int kind, value;
    g_BattleHelpVisible = 1;
    int *a = &g_BattleHelpMode;
    *a = 8;
    kind = unit->side;
    g_BattleHelpImage = 0;
    if (kind >= 2) {
        g_BattleHelpImage = 0x1F40095;
        value = unit->damageTotal;
    } else {
        int b = Battle_TestFlags(0x84);
        kind = unit->side;
        value = unit->damageTotal;
        if (b)
            g_BattleHelpImage = 0x1F40098;
        else {
            int id = unit->state;
            if (id == 0x1F || id == 0x20)
                g_BattleHelpImage = 0x1F40097;
            else
                switch (id) {
                case 0xC:
                case 0xD:
                case 0xE:
                    g_BattleHelpImage = 0x1F40093;
                    break;
                case 8:
                case 9:
                case 0xA:
                case 0xB:
                    g_BattleHelpImage = 0x1F40099;
                    break;
                case 0xF:
                case 0x10:
                case 0x11:
                    g_BattleHelpImage = 0x1F40094;
                    break;
                case 0x12:
                case 0x13:
                    g_BattleHelpImage = 0x1F40098;
                    break;
                default:
                    g_BattleHelpImage = 0x1F400A5;
                    break;
                }
        }
    }
    g_BattleHelpValue = Lim(value);
    int on = 0;
    if (kind != 0 && kind != 2)
        on = 1;
    g_BattleHelpSide = on;
}

void BattleHud_ShowText(BattleHud *hud, int p1, int frames)
{
    HudText_Clear(((char *)&hud->message));
    HudText_Set(((char *)&hud->message), p1, frames);
}

void BattleHud_HideLog(BattleHud *hud)
{
    hud->logFadeState = 0;
    hud->logFadeFrame = 0;
    BattleHud_HideLogParts(hud);
    Layout_SetFlags(&hud->helpLayout, g_LayoutHidden);
}

void BattleHud_OpenDialog(int dialog)
{
    int new_var;
    int iVar1;
    new_var = 1;
    if (new_var) {
    }
    if (1) {
    }
    if (new_var) {
    }
    iVar1 = (int)Chunk_Find((int *)(dialog + 0x710), 4);
    dialog = dialog + 0x5e0;
    if (iVar1 != 0) {
        PopupDialog_SetNoPause((PopupDialog *)dialog, 1);
        PopupDialog_SetMode((PopupDialog *)dialog, 4);
        PopupDialog_SetText((PopupDialog *)dialog, (const char *)iVar1, 0);
        PopupDialog_Update((SvtSelect *)dialog);
        Sound_PlaySeIndex((Sound *)g_Sound, 0x1e, new_var, 0, 0x7f, 0x40);
    }
}

struct GetDialogResultView {
    char pad0[0x6E0];
    int dialogState;
    int dialogChoice;
};

int BattleHud_GetDialogResult(BattleHudView *battleHudView)
{
    GetDialogResultView *p0 = (GetDialogResultView *)battleHudView;
    if (!(p0->dialogState != 0)) {
        if (!(p0->dialogChoice == 0)) {
            if (!(p0->dialogChoice != 1)) {
                return -1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

void BattleHud_ShowTurnCount(BattleHud *hud)
{
    hud->turnCountVisible = 1;
}

void BattleHud_HideTurnCount(BattleHud *hud)
{
    hud->turnCountVisible = 0;
}

void BattleHud_DrawUnitPanels(BattleHud *battleHud)
{
    int var_s1;

    var_s1 = 0;
    do {
        BattleHud_DrawUnitPanel(battleHud, var_s1);
        var_s1 += 1;
    } while (var_s1 < 2);
}

void BattleHud_DrawItemList(BattleHud *hud)
{
    Pos3W v(0, 0, 0);
    Color c;
    Layout_ReadPartPosColor(&hud->supportLayout, 4, &v, &c);
    Vec2Zero a;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_icon), (Vec2 *)&a);
    Vec2Zero b;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_font), (Vec2 *)&b);
    Vec2Zero d;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_no_00), (Vec2 *)&d);
    Vec2Zero e;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_stock), (Vec2 *)&e);
    int top = hud->supportKind[hud->supportCursor] - hud->supportKind[hud->supportRow];
    bool none = 1;
    for (int i = 0; i < 6; i++) {
        int count = 0;
        int col = c.a << 24 | 0xF0F0F0;
        if (hud->supportKind[hud->supportRow] == i)
            col = c.a << 24 | 0x48300D;
        if (Flag_Get(FLAG_ITEMS_LOCKED))
            col = c.a << 24 | 0x969696;
        void *it = Item_GetOwnedInCategory((int)((unsigned)top + i), 0, &count);
        if (it) {
            BattleHud_DrawItemRow(a.x, a.y, b.x, b.y, d.x, d.y, e.x, e.y, (Item *)it, i,
                hud->supportKind[hud->supportRow] == i, count, col, *(int *)&c);
            none = 0;
        }
    }
    if (none) {
        g_BattleHelpVisible = 1;
        g_BattleHelpMode = 0;
        g_BattleHelpMode |= 0x10;
    }
}

void BattleHud_DrawDamage(BattleHud *hud)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (hud->damageMarkers[i].on) {
            Layout_Draw(&hud->damageLayouts[i]);
        }
    }
}

void BattleHud_LoadResult(BattleHud *hud)
{
    TexBank_Load((char *)s_battle_interface_result_00_txb, 0x1F5, 0);
    LayoutRes_Load(s_battle_interface_result_all_00_dat, 0x7D4, (void *)1);
    Layout_Setup(&hud->resultLayout, 0x7D4, 0x7D0, 0x1F5, 1, 1);
    int i;
    for (i = 0; i < 36; i++)
        g_ResultParts[i] = Layout_FindPartIndex(&hud->resultLayout, (const char *)g_ResultPartNames[i]);
    Layout_ShowPartNamed(&hud->resultLayout, (const char *)g_ResultPartNames[18], 0);
    Layout_SetPart(&hud->resultLayout, 0, 0x134000B);
    Layout_SetPart(&hud->resultLayout, 0x3C, 0x1340042);
    Layout_SetPart(&hud->resultLayout, 0x3D, 0x1340042);
    Layout_ShowPart(&hud->resultLayout, 0x39, 0);
    Layout_PlayMotion(&hud->resultLayout, 0xE, 1, 0);
    Layout_Update(&hud->resultLayout);
}

struct H {
    BattleHud *s;
    void *l;

    H(BattleHud *a) : s(a), l(((char *)&a->evenLayout)) {}
};

void BattleHud_UpdateEven(BattleHud *hud)
{
    if (hud->evenVisible) {
        H saved(hud);
        int end = Layout_IsMotionStop((Layout *)saved.l);
        hud = saved.s;
        Layout *layout = (Layout *)saved.l;
        if (end)
            hud->evenVisible = 0;
        Layout_Update(layout);
    }
}

void BattleHud_DrawEven(BattleHud *hud)
{
    if (!(hud->evenVisible == 0)) {
        Layout_Draw(&hud->evenLayout);
    }
}

void BattleHud_DrawRecovery(BattleHud *hud)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (hud->recoveryMarkers[i].on) {
            Layout_Draw(&hud->recoveryLayouts[i]);
        }
    }
}

struct Counter;

struct Pairs {
    const char *secondTens, *secondOnes;
    const char *firstTens, *firstOnes;
};

struct Labels {
    char pad00[0x4C];
    Pairs pairs;
};

static inline void Clamp(int &value, const int &low, const int &high)
{
    if (value < low)
        value = low;
    else if (high < value)
        value = high;
}

void BattleHud_SetResultLevels(BattleHud *counter, int first, int second)
{
    Clamp(first, 0, 99);
    Clamp(second, 0, 99);
    Pairs labels;
    labels.secondTens = ((Labels *)g_ResultPartNames)->pairs.secondTens;
    labels.secondOnes = ((Labels *)g_ResultPartNames)->pairs.secondOnes;
    labels.firstTens = ((Labels *)g_ResultPartNames)->pairs.firstTens;
    labels.firstOnes = ((Labels *)g_ResultPartNames)->pairs.firstOnes;
    BattleHud_SetTwoDigits((BattleHud *)((Counter *)counter), first, labels.firstTens, labels.firstOnes);
    BattleHud_SetTwoDigits((BattleHud *)((Counter *)counter), second, labels.secondTens, labels.secondOnes);
}

void BattleHud_SetTwoDigits(BattleHud *counter, int value, const char *tens, const char *ones)
{
    Layout *layout = &counter->resultLayout;
    LayoutColor color = Layout_GetPartColorNamed(layout, ones);
    int high = value / 10;
    Layout_SetPartNamed(layout, tens, (int)(const char *)(0x1340038 + high));
    LayoutColor highColor = color;
    if (high == 0) {
        highColor = Layout_GetPartColorNamed(layout, tens);
    }
    Layout_SetPartColorNamed(layout, tens, highColor);
    int low = value % 10;
    Layout_SetPartNamed(layout, ones, (int)(const char *)(0x1340038 + low));
    LayoutColor lowColor = color;
    if (low == 0) {
        lowColor = Layout_GetPartColorNamed(layout, ones);
    }
    Layout_SetPartColorNamed(layout, ones, lowColor);
}

void BattleHud_HideLogParts(BattleHud *hud)
{
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (const char *)(&s_damage_pc), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (const char *)(&s_damage_enm), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (const char *)(&s_log_pc_bg), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (const char *)(&s_log_enm_bg), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (const char *)(&s_cmd_pc_00), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (const char *)(&s_cmd_enm_00), 0);
}

void BattleHud_EndLevelUp(BattleHud *hud)
{
    int changed;
    int v;
    Layout *layout;
    hud->resultState = 3;
    {
        int on = 1;
        Sound_PlaySeIndex((Sound *)g_Sound, 0x20, on, 0, 0x7F, 0x40);
    }
    changed = 0;
    v = ServantSkill_Count(0, 0);
    layout = &hud->resultLayout;
    if (v != hud->skillCount) {
        Battle *battle;
        hud->skillCount = v;
        changed = 1;
        battle = Battle_Get();
        if (battle) {
            battle->flags |= 0x200000;
            hud->resultTimer = 0;
            hud->supportFlags |= 4;
        }
    }
    if (hud->levelUps <= 0)
        Layout_PlayMotion(layout, 0xB, 1, 0);
    else if (changed)
        Layout_PlayMotion(layout, 0xC, 1, 0);
    else
        Layout_PlayMotion(layout, 0xD, 1, 0);
    hud->levelUps++;
}

void BattleHud_CheckNewSkill(BattleHud *hud)
{
    int result = ServantSkill_GetNew();
    if (result != -1) {
        hud->newSkill = result;
    } else {
    }
}

void BattleHud_GetHouguImages(
    int index, int unused, int kind, int action, int *first, int *second, int *third, const char **label)
{
    *first = -1;
    *third = -1;
    *second = -1;
    if (index >= 0) {
        switch (kind) {
        case 6:
            *first = 0x1f80026;
            *third = 0x1f80031;
            *second = 0x1f80010;
            break;
        case 9:
            *first = 0x1f80025;
            *third = 0x1f80030;
            *second = 0x1f80010;
            break;
        case 12:
            *first = 0x1f8002b;
            *third = 0x1f80032;
            *second = 0x1f8001f;
            break;
        case 15:
            *first = 0x1f80020;
            *third = 0x1f8002c;
            *second = 0x1f8001b;
            break;
        case 7:
            *first = 0x1f80029;
            *third = -1;
            *second = 0x1f8001d;
            break;
        case 18:
            *first = 0x1f80021;
            *third = -1;
            *second = 0x1f80010;
            break;
        case 27:
            *first = 0x1f8002a;
            *third = -1;
            *second = 0x1f80028;
            break;
        }
    } else {
        switch (action) {
        case 80:
            *third = 0x1f8002f;
            *second = 0x1f80024;
            *label = s_name_02;
            break;
        case 72:
            *second = 0x1f8000e;
            *label = s_name_02;
            break;
        case 102:
        case 103:
            *second = 0x1f80027;
            *label = s_name_02;
            break;
        case 84:
            *third = 0x1f8002e;
            *second = 0x1f80023;
            *label = s_name_02;
            break;
        case 94:
            *third = 0x1f8002d;
            *second = 0x1f80022;
            *label = s_name_02;
            break;
        case 76:
            *second = 0x1f80010;
            *label = s_name_02;
            break;
        case 118:
        case 121:
        case 124:
        case 127:
            *second = 0x1f80033;
            *label = s_name_02;
            break;
        }
    }
}

struct BattleUnitView : BattleUnit {
    int Id() const { return kind; }

    Actor *Act() const { return actor; }
};

void BattleHud_DrawUnitName(BattleUnitView *view, int which, int pri)
{
    Pos3 pos;
    LayoutColor c;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    c.word = 0;
    Battle *battle = Battle_Get();
    int v = 0, u = 0, w = 80;
    if (battle) {
        if (which == 0) {
            Layout *layout = (Layout *)battle->hud;
            Layout_ReadPartPos3(layout, Layout_FindPart(layout, s_btl_name_00), (Vec4 *)&pos);
            c = Layout_GetPartColorNamed((Layout *)battle->hud, s_btl_name_00);
            u = 0;
            v = 0x30;
        } else if (which == 1) {
            Layout *layout = (Layout *)battle->hud;
            Layout_ReadPartPos3(layout, Layout_FindPart(layout, s_btl_name_01), (Vec4 *)&pos);
            c = Layout_GetPartColorNamed((Layout *)battle->hud, s_btl_name_01);
            u = 0;
            v = 0x40;
        }
    }
    Actor *act = view->actor;
    int id = view->kind;
    int tex;

    if (Chara_GetKind(act) == 2) {
        tex = 0x1F400B0;
        if (id < 0x61)
            tex = 0x1F4003C;
        int y = -1, x = -1;
        switch (id) {
        case 0x3A:
            x = 0x0;
            y = 0x0;
            break;
        case 0x3C:
            x = 0x0;
            y = 0x10;
            break;
        case 0x3B:
            x = 0x0;
            y = 0x20;
            break;
        case 0x39:
            x = 0x0;
            y = 0x30;
            break;
        case 0x3D:
            x = 0x0;
            y = 0x40;
            break;
        case 0x3F:
            x = 0x0;
            y = 0x50;
            break;
        case 0x40:
            x = 0x0;
            y = 0x60;
            break;
        case 0x3E:
            x = 0x0;
            y = 0x70;
            break;
        case 0x42:
            x = 0x0;
            y = 0x80;
            break;
        case 0x44:
            x = 0x0;
            y = 0x90;
            break;
        case 0x45:
            x = 0x0;
            y = 0xA0;
            break;
        case 0x43:
            x = 0x0;
            y = 0xB0;
            break;
        case 0x47:
            x = 0x0;
            y = 0xC0;
            break;
        case 0x49:
            x = 0x0;
            y = 0xD0;
            break;
        case 0x4A:
            x = 0x0;
            y = 0xE0;
            break;
        case 0x48:
            x = 0x0;
            y = 0xF0;
            break;
        case 0x4C:
            x = 0x80;
            y = 0x0;
            break;
        case 0x4E:
            x = 0x80;
            y = 0x10;
            break;
        case 0x4F:
            x = 0x80;
            y = 0x20;
            break;
        case 0x4D:
            x = 0x80;
            y = 0x30;
            break;
        case 0x51:
            x = 0x80;
            y = 0x40;
            break;
        case 0x53:
            x = 0x80;
            y = 0x50;
            break;
        case 0x52:
            x = 0x80;
            y = 0x60;
            break;
        case 0x56:
            x = 0x80;
            y = 0x70;
            break;
        case 0x58:
            x = 0x80;
            y = 0x80;
            break;
        case 0x59:
            x = 0x80;
            y = 0x90;
            break;
        case 0x57:
            x = 0x80;
            y = 0xA0;
            break;
        case 0x5B:
            x = 0x80;
            y = 0xB0;
            break;
        case 0x5D:
            x = 0x80;
            y = 0xC0;
            break;
        case 0x5C:
            x = 0x80;
            y = 0xD0;
            break;
        case 0x60:
            x = 0x80;
            y = 0xE0;
            break;
        case 0x62:
            x = 0x0;
            y = 0x0;
            break;
        case 0x61:
            x = 0x0;
            y = 0x10;
            break;
        case 0x65:
            x = 0x0;
            y = 0x20;
            break;
        case 0x67:
            x = 0x0;
            y = 0x30;
            break;
        case 0x66:
            x = 0x0;
            y = 0x40;
            break;
        case 0x6A:
            x = 0x0;
            y = 0x50;
            break;
        case 0x6C:
            x = 0x0;
            y = 0x60;
            break;
        case 0x6F:
            x = 0x0;
            y = 0x70;
            break;
        case 0x79:
            x = 0x0;
            y = 0x80;
            break;
        case 0x7E:
            x = 0x0;
            y = 0x90;
            break;
        case 0x8E:
            x = 0x80;
            y = 0xC0;
            break;
        case 0x8F:
            x = 0x0;
            y = 0xA0;
            break;
        case 0x91:
            x = 0x0;
            y = 0xB0;
            break;
        case 0x90:
            x = 0x0;
            y = 0xC0;
            break;
        case 0x92:
            x = 0x0;
            y = 0xD0;
            break;
        case 0x85:
            x = 0x0;
            y = 0xE0;
            break;
        case 0x86:
            x = 0x0;
            y = 0xF0;
            break;
        case 0x84:
            x = 0x80;
            y = 0x0;
            break;
        case 0x88:
            x = 0x80;
            y = 0x10;
            break;
        case 0x80:
            x = 0x80;
            y = 0x20;
            break;
        case 0x81:
            x = 0x80;
            y = 0x30;
            break;
        case 0x7F:
            x = 0x80;
            y = 0x40;
            break;
        case 0x83:
            x = 0x80;
            y = 0x50;
            break;
        case 0x8A:
            x = 0x80;
            y = 0x60;
            break;
        case 0x89:
            x = 0x80;
            y = 0x70;
            break;
        case 0x8D:
            x = 0x80;
            y = 0x80;
            break;
        case 0x94:
            x = 0x80;
            y = 0x90;
            break;
        case 0x97:
            x = 0x80;
            y = 0xA0;
            break;
        case 0x74:
            x = 0x80;
            y = 0xB0;
            break;
        case 0x41:
        case 0x46:
        case 0x4B:
        case 0x50:
        case 0x54:
        case 0x55:
        case 0x5A:
        case 0x5E:
        case 0x5F:
        case 0x63:
        case 0x64:
        case 0x68:
        case 0x69:
        case 0x6B:
        case 0x6D:
        case 0x6E:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x73:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x82:
        case 0x87:
        case 0x8B:
        case 0x8C:
        case 0x93:
        case 0x95:
        case 0x96:
            break;
        }
        if ((x | y) >= 0) {
            pos.x -= 48.0f;
            u = x;
            v = y;
            w = 0x80;
        } else
            tex = 0x1F4003B;
    } else {
        tex = 0x1F4003B;
        switch (id) {
        case CHARA_SABER:
        case CHARA_GAWAIN:
            u = 0x0;
            v = 0x0;
            break;
        case CHARA_ARCHER:
            u = 0x0;
            v = 0x10;
            break;
        case CHARA_CASTER:
            u = 0x0;
            v = 0x20;
            break;
        case CHARA_GILGAMESH:
            u = 0x0;
            v = 0x60;
            break;
        case CHARA_ELIZABETH_PARTNER:
            u = 0x0;
            v = 0x70;
            break;
        case CHARA_BB_MOONCANCER:
        case CHARA_BB:
            u = 0xA0;
            v = 0x0;
            w = 0x60;
            break;
        case CHARA_CU_CHULAINN:
        case CHARA_ELIZABETH:
            u = 0x50;
            v = 0x30;
            break;
        case CHARA_ELIZABETH_2:
            u = 0x50;
            v = 0x40;
            break;
        case CHARA_PASSIONLIP:
        case CHARA_MELTLILITH:
            u = 0x50;
            v = 0x0;
            break;
        case CHARA_KARNA:
            if (act->charaId == 0x4C) {
                u = 0x50;
                v = 0x60;
            } else {
                u = 0x50;
                v = 0x30;
            }
            break;
        case CHARA_KIARA:
            u = 0xA0;
            v = 0x10;
            w = 0x60;
            break;
        case CHARA_ROBIN:
            u = 0xA0;
            v = 0x20;
            break;
        case 0x19:
            u = 0x50;
            v = 0x10;
            break;
        case CHARA_ARCHER_3:
            u = 0x50;
            v = 0x20;
            break;
        case CHARA_CASTER_3:
            u = 0x50;
            v = 0x50;
            break;
        case 0x2A:
        case CHARA_ARCHER_2:
        case CHARA_CASTER_2:
        case CHARA_GILGAMESH_2:
            u = 0x50;
            v = 0x70;
            break;
        case CHARA_GAWAIN_2:
            u = 0xA0;
            v = 0x30;
            break;
        case 0x16:
        case 0x17:
        case CHARA_ROBIN_2:
        case 0x1B:
        case 0x1C:
        case 0x1D:
            break;
        }
    }
    {
        float fw = w, py = pos.y, fu = u, fv = v;
        BattleHud_DrawImageRect((c.a << 24) | 0xFFFFFF, tex, 0, 0, pri, pos.x, py, fw, 16.0f, fu, fv);
    }
}

struct BattleView : Battle {
    BattleSide *Ptr(int i)
    {
        BattleSide *s = side;
        return s + i;
    }
};

inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_Update(BattleHud *hud)
{
    g_HudMpDrain = 0.0f;
    if (hud->cmdPanelKind != -1) {
        if (Battle_ShowsTurnLimit()) {
            BattleView *battle = (BattleView *)Battle_Get();
            if (hud->cmdPanelKind == 3 && hud->cmdLayout.motion == 3 && Layout_IsMotionStop(&hud->cmdLayout) &&
                hud->cmdPanelFlags == 0 && hud->cmdPanelOpen)
                hud->cmdPanelOpen = false;
            if (!(hud->supportFlags & 2)) {
                if (hud->resultTimer >= 13) {
                    Se(0x22, true);
                    hud->resultTimer = 0;
                    hud->supportFlags |= 2;
                } else
                    hud->resultTimer++;
            }
            Layout_Update(&hud->turnLimitLayout);
            int k = battle->turn;
            float step;
            if (k == 0)
                step = 0.05f;
            else if (k == 1)
                step = 0.06666667f;
            else
                step = 0.1f;
            hud->blinkTimer[3] += step;
            if (hud->blinkTimer[3] > 1.0f) {
                *(bool *)&hud->blinkOn[3] ^= 1;
                hud->blinkTimer[3] = 0.0f;
            }
        }
        BattleHud_UpdateCmdPanel(hud);
        BattleHud_UpdateLog(hud);
    }
    if (hud->cmdPanelVisible)
        Layout_Update((Layout *)hud);
    Layout_Update(&hud->helpLayout);
    BattleHud_UpdateDamage(hud);
    BattleHud_UpdateRecovery(hud);
    if (hud->resultVisible)
        BattleHud_UpdateResult(hud);
    BattleHud_UpdateEven(hud);
    hud->blinkTimer[2] += 0.05f;
    if (hud->blinkTimer[2] > 1.0f) {
        *(bool *)&hud->blinkOn[2] ^= 1;
        hud->blinkTimer[2] = 0.0f;
    }
    hud->blinkTimer[4] += 0.2f;
    if (hud->blinkTimer[4] > 1.0f) {
        *(bool *)&hud->blinkOn[4] ^= 1;
        hud->blinkTimer[4] = 0.0f;
    }
    if (hud->supportFlags & 1)
        BattleHud_UpdateSupport((BattleHudView *)hud);
    BattleView *battle = (BattleView *)Battle_Get();
    if (battle && battle->Ptr(0)->mpUsed > 0 && hud->cmdPanelKind != 3) {
        g_HudMpDrain += (Chara_GetMpPercent((*battle->units)->actor)) - BattleUnit_MpPercent(0);
    }
    if (hud->cmdPanelFlags & 2)
        Layout_Update(&hud->l3C0);
    if (hud->logFadeState != -1 && hud->logFadeState == 0) {
        if (++hud->logFadeFrame > 5)
            hud->logFadeState = 1;
    }
    Layout_Update(&hud->l420);
    switch (hud->messageStep) {
    case 0:
        FadeRect_FadeIn((FadeRect *)hud->messageFade);
        hud->messageStep++;
        break;
    case 1:
        if (--hud->messageFrames <= 0) {
            hud->messageStep++;
            FadeRect_FadeOut((FadeRect *)hud->messageFade);
        }
        break;
    case 2:
        hud->messageStep = -1;
        break;
    }
    FadeRect_Update((Rect *)hud->messageFade);
    PopupDialog_Update((SvtSelect *)hud->dialog);
}

struct Rect {
    float x, y, w, h;
};

void BattleHud_Draw(BattleHud *hud)
{
    Battle *battle = Battle_Get();
    if (battle && !battle->active)
        return;
    if (hud->turnCountVisible) {
        if (battle->turnLimit > 0) {
            int n = battle->turnLimit - battle->turn;
            if (n >= 10)
                n = 9;
            else if (n < 0)
                n = 0;
            Layout_ShowPartNamed((Layout *)hud, s_act_no_00, true);
            Layout_SetPartNamed((Layout *)hud, s_act_no_00, g_BattleHudDigitImages[n]);
            Layout_ShowPartNamed((Layout *)hud, s_turn_no_00, false);
            Layout_ShowPartNamed((Layout *)hud, s_turn_no_01, false);
            Layout_SetPartNamed((Layout *)hud, s_turn_name, 0x1F400C0);
        } else {
            Layout_ShowPartNamed((Layout *)hud, s_act_no_00, false);
            Layout_ShowPartNamed((Layout *)hud, s_turn_no_00, true);
            Layout_ShowPartNamed((Layout *)hud, s_turn_no_01, true);
            int n = battle->turn + 1;
            if (n >= 100)
                n = 99;
            int hi = n / 10;
            n = n % 10;
            Layout_SetPartNamed((Layout *)hud, s_turn_no_01, g_BattleHudDigitImages[hi]);
            Layout_SetPartNamed((Layout *)hud, s_turn_no_00, g_BattleHudDigitImages[n]);
            Layout_SetPartNamed((Layout *)hud, s_turn_name, 0x1F400BF);
        }
    } else {
        Layout_ShowPartNamed((Layout *)hud, s_act_no_00, true);
        Layout_ShowPartNamed((Layout *)hud, s_turn_no_00, false);
        Layout_ShowPartNamed((Layout *)hud, s_turn_no_01, false);
        Layout_SetPartNamed((Layout *)hud, s_turn_name, 0x1F400BE);
    }
    int vis = 1;
    if (hud->cmdPanelKind == -1)
        vis = 0;
    else {
        if (Battle_ShowsTurnLimit() && hud->cmdPanelFlags == 0)
            Layout_Draw(&hud->turnLimitLayout);
        BattleHud_DrawCmdPanel(hud);
        BattleHud_DrawLog(hud);
    }
    if (hud->resultVisible)
        BattleHud_DrawResult(hud);
    else {
        if (hud->logFadeState != -1) {
            int al = 255;
            if (hud->logFadeState == 0) {
                al = ((hud->logFadeFrame - 1) * hud->logFadeFrame / 2) * 255 / 15;
            }
            unsigned int col = (al << 24) | 0xFFFFFF;
            Pos2 at(145.0f, 256.0f);
            Pos2 dum;
            BattleHud_DrawSprite(at.x, at.y, 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1F400A4, 0, 12, true, true);
            BattleHud_HideLogParts(hud);
            Layout_SetFlags(&hud->helpLayout, g_LayoutHidden);
        }
        if (vis)
            BattleHud_DrawUnitPanels(hud);
        if (hud->cmdPanelVisible)
            Layout_Draw((Layout *)hud);
        BattleHud_DrawDamage(hud);
        BattleHud_DrawRecovery(hud);
        BattleHud_DrawEven(hud);
        if (hud->helpVisible)
            BattleHud_DrawHelp();
        if (hud->supportFlags & 1)
            BattleHud_DrawSupport((BattleHudView *)hud);
        if (hud->cmdPanelFlags & 2)
            Layout_Draw(&hud->l3C0);
        Layout_Draw(&hud->l420);
        Layout_Draw(&hud->helpLayout);
        if (hud->messageStep >= 0) {
            Rect r;
            r.x = 0.0f;
            r.y = 240.0f;
            r.w = 480.0f;
            r.h = 272.0f;
            FadeRect_SetRect(hud->messageFade, &r);
            FadeRect_Draw((FadeRect *)hud->messageFade);
            Pos2 pos(240.0f, (r.y + r.h) * 0.5f);
            const char *text = hud->message;
            int w = Text_Measure(text, (int)g_LayoutTextScale.x, -1);
            pos.x -= (float)(w >> 1);
            Layout_DrawText(&hud->helpLayout, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, text, -1, 0, 3);
        }
        PopupDialog_Draw((PopupDialog *)hud->dialog);
    }
}

struct Chara {
    char p[0x14];
    int id;
    char q[0x1B78];
    int skin;
};

inline bool Ready(int k)
{
    bool r = false;
    switch (k) {
    case 0:
    case 4:
    case 5:
    case 7:
    case 8:
    case 10:
        r = true;
        break;
    }
    return r;
}

bool BattleHud_LoadVs(BattleHud *hud)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return false;
    bool ok = false;
    switch (battle->vsType) {
    case 0:
    case 4:
    case 5:
    case 7:
    case 8:
    case 10:
        ok = true;
        break;
    }
    if (!ok || hud->vsLoaded)
        return true;
    if (!BattleEffect_IsVsLoaded())
        return false;
    char path[256];
    sprintf(path, s_battle_interface_vs_btl_vs_dat);
    LayoutRes_Load(path, 0x7DA, (void *)1);
    sprintf(path, s_battle_interface_vs_btl_vs_mob);
    ResTable_Add(path, 0x7D2);
    sprintf(path, s_battle_interface_vs_btl_vs_txb);
    TexBank_Load(path, 0x1F8, 0);
    Layout_Setup(&hud->vsLayout, 0x7DA, 0x7D2, 0x1F8, 1, 1);
    Layout_SetPartNamed(&hud->vsLayout, s_shar_32x32_00, 0x134000C);
    if (hud->vsStep != -1)
        Layout_PlayMotion(&hud->vsLayout, hud->vsStep, 1, 0);
    int ids[2];
    for (int i = 0; i < 2; i++)
        ids[i] = -1;
    int id = -1;
    BattleUnit *u0 = At(battle->units, 0);
    Chara *ch;
    if (u0 && (ch = ((Chara *)u0->actor)))
        id = ch->id;
    CharaId_GetVsImage(id, ids);
    if (ids[0] != -1)
        Layout_SetPartNamed(&hud->vsLayout, s_name_00, ids[0]);
    BattleUnit *u3 = At(battle->units, 3);
    int a = -1, as = -1;

    if (u3 && ((Chara *)u3->actor)) {
        a = ((Chara *)u3->actor)->id;
        as = ((Chara *)u3->actor)->skin;
    }
    BattleUnit *u1 = At(battle->units, 1);
    int c = -1, cs = -1;
    if (u1 && ((Chara *)u1->actor)) {
        c = ((Chara *)u1->actor)->id;
        cs = ((Chara *)u1->actor)->skin;
    }
    int o1 = -1, o2 = -1, o3 = -1;
    const char *n = 0;
    BattleHud_GetHouguImages(a, c, as, cs, &o1, &o2, &o3, &n);
    if (ids[0] != -1) {
        const char *name = n ? n : s_name_01;
        Layout_SetPartNamed(&hud->vsLayout, s_name_02, o1);
        Layout_SetPartNamed(&hud->vsLayout, name, o2);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_00, o3);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_01, o3);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_02, o3);
        if (n)
            Layout_ShowPartNamed(&hud->vsLayout, s_name_01, false);
        else
            Layout_ShowPartNamed(&hud->vsLayout, s_name_01, true);
    }
    hud->vsLoaded = true;
    return true;
}

struct Side {
    int w[67];

    Side() { BattleSide_Ctor(this); }

    ~Side() { BattleSide_Dtor(this, 2); }
};

void BattleHud_SetLog(BattleHud *hud, int who, bool hide)
{
    Layout_ClearFlags(&hud->helpLayout, g_LayoutHidden);
    int ta = -1, tb = -1;
    if (hide) {
        if (who == 0) {
            Layout_ShowPartNamed(&hud->helpLayout, s_log_enm_bg, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_00, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_00, 0x1F400C6);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_00, -1);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_01, 0x1F40098);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_01, -1);
        } else if (who == 1) {
            Layout_ShowPartNamed(&hud->helpLayout, s_log_pc_bg, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_00, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_00, -1);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_00, 0x1F400C7);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_01, -1);
            Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_01, 0x1F40098);
        }
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
        Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
    } else {
        Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_00, 0x1F400C6);
        Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_00, 0x1F400C7);
        int turn = Battle_GetActionIdx();
        Side a = Battle_GetSide(0);
        int id = a.w[turn];
        if (BattleCmd_IsAttack(id))
            ta = 0x1F40099;
        else if (BattleCmd_IsBreak(id))
            ta = 0x1F40093;
        else if (BattleCmd_IsGuard(id))
            ta = 0x1F40094;
        else if (BattleCmd_IsSkill(id))
            ta = 0x1F400A5;
        else if (BattleCmd_IsHougu(id))
            ta = 0x1F40097;
        Layout_SetPartNamed(&hud->helpLayout, s_cmd_pc_01, ta);
        Side b = Battle_GetSide(1);
        int id2 = b.w[turn];
        if (BattleCmd_IsAttack(id2))
            tb = 0x1F40099;
        else if (BattleCmd_IsBreak(id2))
            tb = 0x1F40093;
        else if (BattleCmd_IsGuard(id2))
            tb = 0x1F40094;
        else if (BattleCmd_IsSkill(id2))
            tb = 0x1F400A5;
        else if (BattleCmd_IsHougu(id2))
            tb = 0x1F40097;
        Layout_SetPartNamed(&hud->helpLayout, s_cmd_enm_01, tb);
        if (who == 0) {
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, true);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, true);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
        } else if (who == 1) {
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, true);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, true);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, false);
            Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
        }
    }
}

void BattleHud_UpdateCmdPanel(BattleHud *hud)
{
    Battle *battle = Battle_Get();
    if (battle) {
        if (BattleHud_IsCmdPanelReady(hud)) {
            if (hud->lastActionIdx != battle->actionIdx) {
                hud->lastActionIdx = battle->actionIdx;
                hud->blinkOn[0] = false;
                hud->blinkTimer[0] = 0.0f;
            }
            hud->blinkTimer[0] += 0.05f;
            if (hud->blinkTimer[0] > 1.0f) {
                *(bool *)&hud->blinkOn[0] ^= 1;
                hud->blinkTimer[0] = 0.0f;
            }
            hud->blinkTimer[1] += 0.05f;
            if (hud->blinkTimer[1] > 1.0f) {
                *(bool *)&hud->blinkOn[1] ^= 1;
                hud->blinkTimer[1] = 0.0f;
            }
            for (int i = 0; i < 6; i++) {
                if (hud->supportMarks[i].on) {
                    if (++hud->supportMarks[i].time > 16)
                        hud->supportMarks[i].on = false;
                }
            }
        } else if (hud->cmdPanelKind == 0 || hud->cmdPanelKind == 1) {
            if (Layout_IsMotionStop((Layout *)hud)) {
                if (hud->cmdPanelFlags & 1) {
                    hud->cmdPanelFlags &= ~1;
                    hud->cmdPanelFlags |= 2;
                    int m = -1;
                    switch (hud->cmdPanelRequest - 1) {
                    case 1:
                        m = 0x12;
                        break;
                    case 2:
                        m = 0x13;
                        break;
                    case 3:
                        m = 0x14;
                        break;
                    }
                    if (m >= 0) {
                        Layout_PlayMotion(&hud->l3C0, m, 1, 0);
                        D_08A286AC = 0;
                    } else
                        hud->cmdPanelFlags = 0;
                } else if (hud->cmdPanelFlags & 2) {
                    if (D_08A286AC == 0x62)
                        Play(0x77, false);
                    if (Layout_IsMotionStop(&hud->l3C0))
                        hud->cmdPanelFlags = 0;
                    D_08A286AC++;
                } else {
                    if (!hud->cmdPanelShown) {
                        hud->cmdPanelShown = true;
                        Battle_PlayTurnVoice(battle);
                    }
                    bool ch = false;
                    if (hud->revealIndex < 0) {
                        hud->revealIndex = 0;
                        ch = true;
                    }
                    for (int i = 0; i < hud->foeCmdCount; i++) {
                        bool ok = hud->revealIndex >= i;
                        if (!ok && hud->revealFrames[i - 1] >= 3) {
                            if (hud->revealFrames[i - 1] == 3) {
                                hud->revealIndex++;
                                ch = true;
                            }
                            ok = true;
                        }
                        if (ok) {
                            if (++hud->revealFrames[i] > 16) {
                                hud->revealFrames[i] = 17;
                                if (i == hud->foeCmdCount - 1)
                                    hud->revealing = false;
                            }
                        }
                    }
                    if (ch)
                        Play(0xC, false);
                }
            }
        }
    }
}

struct __attribute__((aligned(16))) A2 : Vec2 {};

void BattleHud_DrawLog(BattleHud *hud)
{
    float ang = 0.0f;
    A2 sc;
    LayoutColor c;
    LayoutColor c0, c1;
    if (hud->logId != -1) {
        int tex = -1;
        if (hud->logLevel >= 7)
            tex = 0x1F400C3;
        else if (hud->logLevel > 0)
            tex = hud->logLevel + 0x1F4003D;
        int alpha = g_BattleLogAlpha[hud->logFrame];
        float k = g_BattleLogScale[hud->logFrame];
        int p = Layout_FindPart((Layout *)hud, s_act_no_00);
        if (tex != -1) {
            c = Layout_GetPartColor((Layout *)hud, p);
            c.a = alpha;
            sc.x = k;
            sc.y = k;
            Layout_SetPartScale((Layout *)hud, p, (const Vec2A *)&sc);
            Layout_SetPartColor((Layout *)hud, p, c);
            Layout_SetPart((Layout *)hud, p, tex);
        } else
            Layout_SetPart((Layout *)hud, p, 0x1F4003E);
    }
    for (int i = 0; i < 2; i++) {
        Battle_IsAutoBattle();
        int id = hud->logTurns[i].id;
        if (id != -1) {
            int tl = 0, tr = 0;
            if (id == 0) {
                tl = 0x1F40012;
                tr = 0x1F40036;
            } else if (id == 1) {
                tl = 0x1F40013;
                tr = 0x1F40037;
            } else if (id == 2) {
                tl = 0x1F40014;
                tr = 0x1F40038;
            } else if (id == 3) {
                tl = 0x1F40011;
                tr = 0x1F40039;
            } else if (id == 4) {
                tl = 0x1F40005;
                tr = 0x1F4003A;
            }
            A2 p0, p1;
            p0.x = 0.0f;
            p0.y = 0.0f;
            p1.x = 0.0f;
            p1.y = 0.0f;
            int a, b, c, d;
            bool on = true;
            if (i == 0) {
                a = Layout_FindPart(&hud->helpLayout, s_bst_font_pc);
                b = Layout_FindPart(&hud->helpLayout, s_bst_icon_pc);
                c = Layout_FindPart(&hud->helpLayout, s_cmd_pc_01);
                d = Layout_FindPart(&hud->helpLayout, s_cmd_pc_01);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_00, false);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_01, false);
            } else {
                a = Layout_FindPart(&hud->helpLayout, s_bst_font_enm);
                b = Layout_FindPart(&hud->helpLayout, s_bst_icon_enm);
                c = Layout_FindPart(&hud->helpLayout, s_cmd_enm_01);
                d = Layout_FindPart(&hud->helpLayout, s_cmd_enm_01);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_00, false);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_01, false);
                on = false;
            }
            Layout_GetPartPos(&hud->helpLayout, a, &p0);
            Layout_GetPartPos(&hud->helpLayout, b, &p1);
            c0 = Layout_GetPartColor(&hud->helpLayout, c);
            c1 = Layout_GetPartColor(&hud->helpLayout, d);
            BattleHud_DrawSprite(p1.x, p1.y, 1.0f, 1.0f, ang, c1.word, 0, 0, tl, 0, 12, 1, true);
            BattleHud_DrawSprite(p0.x, p0.y, 1.0f, 1.0f, ang, c0.word, 0, 0, tr, 0, 12, on, true);
        }
    }
}

struct DrawStatusIconsBattleUnitView : BattleUnit {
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

inline bool AnyN(DrawStatusIconsBattleUnitView *unit)
{
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 3; j++)
            if (unit->effects[i].flags[j])
                return true;
    return false;
}

inline bool Get(const EffectGroup *group, int q, int r)
{
    return (group->flags[q] & (1 << r)) != 0;
}

inline bool K1(const DrawStatusIconsBattleUnitView *unit, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&unit->effects[n], q, r);
}

struct DrawStatusIconsBattleView : Battle {
    BattleUnit *Get(int i)
    {
        if (i < 0 || i >= 4)
            return 0;
        BattleUnit **t = units;
        return t[i];
    }
};

void BattleHud_DrawStatusIcons(BattleHud *hud, int who)
{
    DrawStatusIconsBattleView *battle = (DrawStatusIconsBattleView *)Battle_Get();
    if (!battle)
        return;
    DrawStatusIconsBattleUnitView *unit = (DrawStatusIconsBattleUnitView *)battle->Get(who);
    Pos3 pos;
    LayoutColor c;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int x, y, k;
    if (who == 0) {
        Layout_ReadPartPos3((Layout *)hud, Layout_FindPart((Layout *)hud, s_bst_icon_00), (Vec4 *)&pos);
        c = Layout_GetPartColorNamed((Layout *)hud, s_bst_icon_00);
        float fx = pos.x, fy = pos.y;
        k = hud->supportFlags & 1;
        x = (int)fx;
        y = (int)fy;
    } else {
        Layout_ReadPartPos3((Layout *)hud, Layout_FindPart((Layout *)hud, s_bst_icon_01), (Vec4 *)&pos);
        c = Layout_GetPartColorNamed((Layout *)hud, s_bst_icon_01);
        float fx = pos.x, fy = pos.y;
        k = hud->supportFlags & 1;
        x = (int)fx;
        y = (int)fy;
    }
    int pri = k ? 14 : 12;
    int step = who == 0 ? 19 : -19;
    int cx = x;
    if (!unit)
        return;
    if (unit->F140()) {
        int tex = -1;
        if (unit->Has(1))
            tex = 0x1F4000D;
        else if (unit->Has(2))
            tex = 0x1F4000E;
        else if (unit->Has(4))
            tex = 0x1F40004;
        else if (unit->Has(8))
            tex = 0x1F40005;
        else if (unit->Has(0x20))
            tex = 0x1F400CF;
        if (tex != -1) {
            BattleHud_DrawSprite(
                (float)x, (float)y, 1.0f, 1.0f, 0.0f, (c.a << 24) | 0xFFFFFF, 0, 0, tex, 0, pri, true, true);
            cx += step;
        }
    }
    if (unit->statusMask) {
        BattleHud_DrawSprite(
            (float)cx, (float)y, 1.0f, 1.0f, 0.0f, (c.a << 24) | 0xFFFFFF, 0, 0, 0x1F40011, 0, pri, true, true);
        cx += step;
    }
    if (AnyN(unit)) {
        for (int i = 0; i < 7; i++) {
            for (unsigned int j = 0; j < 20; j++) {
                int tex = -1;
                if (K1(unit, i, g_StatusIconEffects[j])) {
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

struct Hand {
    Actor *a;
};

struct DrawSkillListSide {
    int actor, foe;
    Hand *master;
};

union Flags {
    int v;

    struct {
        int k;
    } b;
};

void BattleHud_DrawSkillList(BattleHud *hud)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    DrawSkillListSide *sd = ((DrawSkillListSide *)battle->units);
    Hand *hand = sd->master;
    if (!hand)
        return;
    Vec3A v;
    LayoutColor c;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Layout_ReadPartPosColor(((char *)&hud->supportLayout), 4, (Pos3W *)&v, (Color *)&c);
    Pos2 icon(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_mp), (Vec2 *)&icon);
    Pos2 cost(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_no_00), (Vec2 *)&cost);
    Pos2 ic(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_icon), (Vec2 *)&ic);
    Pos2 name(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_font), (Vec2 *)&name);
    int top = hud->supportKind[hud->supportCursor] - hud->supportKind[hud->supportRow];
    int none = 1;
    for (int i = 0; i < 6; i++) {
        unsigned int col = (c.a << 24) | 0xF0F0F0;
        int idx = top;
        idx += i;
        int sk = Master_GetEquipSkill(hand->a, (int)((unsigned int)top + i), 0);
        if (sk != -1) {
            if (hud->supportKind[hud->supportRow] == i)
                col = (c.a << 24) | 0x48300D;
            if (!Skill_TryPayMp(sk, hand->a, 0))
                col = (c.a << 24) | 0x969696;
            if (Skill_IsBlocked(sk))
                col = (c.a << 24) | 0x969696;
            BattleHud_DrawSprite(
                icon.x, icon.y + (float)(i * 21), 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1090020, 0, 15, true, true);
            BattleHud_DrawSkillRow((int)ic.x, (int)ic.y, (int)name.x, (int)name.y, (int)cost.x, (int)cost.y, sk, col, i,
                hand->a, hud->supportKind[hud->supportRow] == i, c.word);
            none = 0;
        }
    }
    if (none) {
        g_BattleHelpVisible = 1;
        (*(Flags *)&g_BattleHelpMode).v = 0;
        (*(Flags *)&g_BattleHelpMode).b.k = 16;
    }
    Layout_ReadPartPosColor(((char *)&hud->supportLayout), 0, (Pos3W *)&v, (Color *)&c);
    Actor *actor = hand->a;
    int max = Chara_GetMp(actor);
    int hp = Chara_GetMaxMp(actor);
    int pct = 0;
    if (hp > 0)
        pct = (int)((float)max / (float)hp * 100.0f);
    Pos2 q(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_master_2), (Vec2 *)&q);
    BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, (c.a << 24) | 0xFFFFFF, 0, 0, 0x1F40074, 0, 14, true, true);
    Pos2 num(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_mst_mp), (Vec2 *)&num);
    c = Layout_GetPartColorNamed(&hud->supportLayout, s_mst_mp);
    BattleHud_DrawNumber4(max, (int)num.x, (int)num.y, c, 14, 0x1340016, 12);
    Pos2 bar(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_mst_mpgage), (Vec2 *)&bar);
    int bx = (int)bar.x, by = (int)bar.y;
    float fp = (float)pct;
    BattleHud_DrawPercentBar(bx, by, (c.a << 24) | 0xFFFFFF, 0x1F40028, 0, 0, 14, 0, fp, 0.0f);
}

typedef union PackedColor {
    Color channels;
    unsigned int value;
} PackedColor;

unsigned int BattleHud_GetCmdColor(void *context, int index, int alpha)
{
    PackedColor color;
    color.channels.r = 255;
    color.channels.g = 255;
    color.channels.b = 255;
    color.channels.a = alpha;
    switch (index) {
    case 0:
        color.channels.r = 41;
        color.channels.g = 41;
        color.channels.b = 41;
        break;
    case 1:
        color.channels.r = 6;
        color.channels.b = 172;
        break;
    case 2:
        color.channels.r = 186;
        color.channels.g = 22;
        color.channels.b = 0;
        break;
    case 3:
        color.channels.g = 159;
        color.channels.b = 31;
        break;
    case 4:
        color.channels.r = 41;
        color.channels.g = 41;
        color.channels.b = 41;
        break;
    case 5:
        color.channels.r = 105;
        color.channels.g = 105;
        color.channels.b = 105;
        break;
    case 6:
        color.channels.r = 183;
        color.channels.g = 0;
        color.channels.b = 253;
        break;
    case 7:
        color.channels.r = 253;
        color.channels.g = 217;
        color.channels.b = 0;
        break;
    case 8:
        color.channels.r = 41;
        color.channels.g = 41;
        color.channels.b = 41;
        break;
    }
    return color.value;
}
