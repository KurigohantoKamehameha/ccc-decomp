#include "game/force_inline.h"
#include "game/battle_hud.h"
#include "game/actor.h"
#include "game/array_funcs.h"
#include "game/battle.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_digits.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_hud_globals.h"
#include "game/battle_movement.h"
#include "game/battle_side_funcs.h"
#include "game/battle_skills.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/cha_data_funcs.h"
#include "game/chara_assets_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chunk_funcs.h"
#include "game/digits_funcs.h"
#include "game/dungeon_menu_globals.h"
#include "game/equip_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/hud_globals.h"
#include "game/hud_help.h"
#include "game/hud_help_funcs.h"
#include "game/hud_text_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/level_funcs.h"
#include "game/libc_funcs.h"
#include "game/master_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob.h"
#include "game/money_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/panel_surface.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/selection_parts.h"
#include "game/servant_skill_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/surface_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/text_funcs.h"
#include "game/types.h"
#include "game/unit_pattern_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern int g_BattleListFlags;
extern const int g_HitIconImages[18];
extern const int g_BattleHudDigitImages[10];
extern int g_CmdPanelFrame;
extern const int g_BattleLogAlpha[5];
extern const float g_BattleLogScale[5];
extern const int g_StatusIconEffects[20];
extern int g_BattleHudCmdPartNames[5];
extern const int g_CmdPanelCountImages[6];
extern const char *g_PlayerCmdIconParts[6];
extern const char *g_PlayerCmdParts[6];
extern const char *g_PlayerCmdBgParts[6];
extern const char *g_EnemyCmdIconParts[6];
extern const char *g_EnemyCmdParts[6];
extern const char *g_EnemyCmdBgParts[6];
extern const char *g_CmdPanelIcon00Part;
extern const char *g_CmdPanelIcon02Part;
extern const char *g_CmdPanelIcon01Part;
extern int g_CmdPanelPriority;
extern const char s_fmt_s_2[1], s_fmt_d[1], s_damage_pc[1], s_damage_enm[1], s_log_pc_bg[1], s_log_enm_bg[1], s_icon[1],
    s_list_font[1], s_list_no_00[1], s_stock[1], s_battle_interface_result_00_txb[1],
    s_battle_interface_result_all_00_dat[1], s_cmd_pc_00[1], s_cmd_enm_00[1], s_name_02[1], s_btl_name_00[1],
    s_btl_name_01[1], s_act_no_00[1], s_turn_no_00[1], s_turn_no_01[1], s_turn_name[1],
    s_battle_interface_vs_btl_vs_dat[1], s_battle_interface_vs_btl_vs_mob[1], s_battle_interface_vs_btl_vs_txb[1],
    s_shar_32x32_00[1], s_name_00[1], s_name_01[1], s_tarot01_00[1], s_tarot01_01[1], s_tarot01_02[1], s_chain_pc[1],
    s_chain_no_pc[1], s_chain_enm[1], s_chain_no_enm[1], s_cmd_pc_01[1], s_cmd_enm_01[1], s_bst_font_pc[1],
    s_bst_icon_pc[1], s_bst_font_enm[1], s_bst_icon_enm[1], s_bst_icon_00[1], s_bst_icon_01[1], s_mp[1], s_master_2[1],
    s_mst_mp[1], s_mst_mpgage[1], s_dmg_no[1], s_help_icon[1], s_skl_font_pc[1], s_skl_font_enm[1], s_help_font[1],
    s_battle_interface_btl_menu_dat[1], s_battle_interface_btl_skill_window_dat[1],
    s_battle_interface_btl_dmg_00_dat[1], s_battle_interface_btl_dmg_01_dat[1], s_battle_interface_btl_even_dat[1],
    s_battle_interface_btl_hel_00_dat[1], s_battle_interface_btl_hel_01_dat[1], s_battle_interface_matrix_dir_02_dat[1],
    s_battle_interface_btl_brk_00_dat[1], s_battle_interface_btl_chain_dat[1], s_battle_interface_btl_menu_mob[1],
    s_battle_interface_btl_menu_txb[1], s_battle_interface_matrix_dir_02_txb[1], s_battle_interface_btl_msg_bin[1],
    s_battle_interface_btl_warning_00_dat[1], s_battle_interface_btl_warning_00_txb[1], s_shar_32x32_07[1],
    s_btl_fgt_00[1], s_btl_fgt_01[1], s_btl_fgt_02[1], s_btl_no_01_01[1], s_btl_no_01_02[1], s_btl_no_01_03[1],
    s_btl_no_01_04[1], s_btl_no_01_05[1], s_btl_no_01_06[1], s_btl_no_bg01[1], s_btl_no_bg02[1], s_btl_no_bg03[1],
    s_btl_no_bg04[1], s_btl_no_bg05[1], s_btl_no_bg06[1], s_btl_sign_00[1], s_shar_32x32_01[1], s_btl_cgrbg_00_01[1],
    s_btl_cgrbg_00_02[1], s_btl_cgrbg_00_03[1], s_btl_cgrbg_00_04[1], s_btl_cgrbg_00_05[1], s_btl_cgrbg_00_06[1],
    s_btl_cgrbg_01_01[1], s_btl_cgrbg_01_02[1], s_btl_cgrbg_01_03[1], s_btl_cgrbg_01_04[1], s_btl_cgrbg_01_05[1],
    s_btl_cgrbg_01_06[1], s_btl_csr_00[1], s_cdc_icon_pc[1], s_cdc_bg_pc[1], s_cdc_icon_enm[1], s_cdc_bg_enm[1],
    s_hp_gage_pc[1], s_mp_gage_pc[1], s_hp_gage_enm[1], s_skl_bg[1], s_csr[1], s_shar_32x32_02[1], s_btl_spt_bg[1],
    s_seal_02[1], s_seal_01_01[1], s_btl_slt_08[1], s_btl_slt_01[1], s_seal_01_02[1], s_seal_01_00[1],
    s_btl_no_03_00[1], s_btl_spt_00[1], s_btl_spt_01[1], s_fmt_s_s_2[1], s_not_an_item[1];
}

void BattleHud_DrawImageRect(unsigned int color, int texture, int, int mode, int priority, float x, float y,
    float width, float height, float u, float v)
{
    TexColorVertex quad[4];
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
    Gfx_DrawPoly(quad, 0.0f, 0.0f, 0, mode, texture, 0, priority);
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

inline bool Held(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0 || pad->btn[i].pressed == 1;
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
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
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
    Text_Draw(nameX, nameY + offset + 8, 1.0f, 1.0f, 15, 15, (const char *)ChaData_Text0(skill), 16, color, 0, 0x200000,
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
    Text_Draw(nameX, nameY + row * 21 + 8, 1.0f, 1.0f, 15, 15, item->name, 0, color, 0, 0x200000, 0, 15, 0, 0);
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

void BattleHud_OpenCmdPanel(BattleHud *hud, int kind, bool restart, bool skip, bool on)
{
    Battle *battle = Battle_Get();
    if (battle) {
        hud->helpVisible = 0;
        hud->cmdPanelShown = !on;
        if (kind == 0 || kind == 1 || kind == 4) {
            BattleSide *sd = battle->side;
            hud->foeCmdCount = sd[1].CountUnused();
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

int BattleHud_IsCmdPanelDone(BattleHud *p0)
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

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_OpenSupport(BattleHud *hud, bool on)
{
    if (on) {
        Layout_PlayMotion(&hud->supportLayout, 6, 1, 0);
        hud->supportFlags |= HUD_SUPPORT_OPEN;
        Play(0x1E, 1);
        int n = BattleHud_CountSupport(0);
        ScrollBar_SetupEx(&hud->scrollBar, 126.0f, n * 21, 0xFF92C928, n, 0xFF293E00, 0, 14);
        ScrollBarState t, r;
        ScrollBarState_Assign(&r, &hud->scrollBar.current);
        t = r;
        hud->scrollStates[0] = t;
        ScrollBarState_Dtor(&t, 2);
        hud->supportKind = 0;
    } else {
        hud->supportFlags &= ~HUD_SUPPORT_OPEN;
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
        Pos2W q = BattleHud_GetMarkerPos(hud, hud->damageMarkers[side]);
        *(Pos2W *)&layout->pos = q;
        if (show) {
            int c = 0x1090002;
            if (flags & HIT_MP_DAMAGE)
                c = 0x1090021;
            BattleHud_SetNumber(layout, zn, c);
        } else {
            for (int i = 0; i < 5; ++i)
                Layout_ShowPart(layout, 4 - i, 0);
        }
        flags &= ~HIT_MP_DAMAGE;
        BattleHud_SetHitIcons(layout, flags);
    }
}

extern "C" {
void BattleHud_StartResult(BattleHud *hud, BattleResultInfo result)
{
    BattleHud_OpenCmdPanel(hud, -1, 1, 0, 1);
    hud->helpVisible = 0;
    hud->cmdPanelVisible = 0;
    hud->resultVisible = 1;
    hud->resultSkipped = 0;
    *(BattleResultInfo *)&hud->resultLevel = result;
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
    // Original bug: the test is the wrong way round, so the old maximums are never saved.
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

inline bool IsZero(int v)
{
    return v == 0;
}

int BattleHud_UpdateResultEnd(BattleHud *hud)
{
    if (hud->resultState == 4) {
        Pad *pad = (&g_Pad);
        if (IsZero(pad->btn[9].pressed) || IsZero(pad->btn[10].pressed)) {
            int on = 1;
            Sound_PlaySeIndex(g_Sound, 4, on, 0, 0x7F, 0x40);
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
        Pos2W q = BattleHud_GetMarkerPos(hud, hud->recoveryMarkers[side]);
        *(Pos2W *)&layout->pos = q;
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
        Layout_Update((Layout *)(void *)&hud->vsLayout);
    }
}

void BattleHud_DrawVs(BattleHud *hud)
{
    if (hud->vsStep != -1) {
        Layout_Draw((Layout *)(void *)&hud->vsLayout);
    }
}

int BattleHud_IsVsDone(BattleHud *hud)
{
    return hud->vsStep != -1 ? Layout_IsMotionStop(&hud->vsLayout) != 0 : 1;
}

void BattleHud_PlayVs(BattleHud *hud, int vsStep)
{
    Battle *battle = Battle_Get();
    if (battle && (battle->vsType == 0 || battle->vsType == 4 || battle->vsType == 5 || battle->vsType == 7 ||
                      battle->vsType == 8 || battle->vsType == 0xA)) {
        hud->vsStep = vsStep;
        if (vsStep != -1)
            Layout_PlayMotion(&hud->vsLayout, vsStep, 1, 0);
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
    HudText_Clear((HudText *)&hud->message);
    HudText_Set((HudText *)&hud->message, p1, frames);
}

void BattleHud_HideLog(BattleHud *hud)
{
    hud->logFadeState = 0;
    hud->logFadeFrame = 0;
    BattleHud_HideLogParts(hud);
    Layout_SetFlags(&hud->helpLayout, g_LayoutHidden);
}

void BattleHud_OpenDialog(BattleHud *hud)
{
    int volume = 1;
    const char *text = (const char *)Chunk_Find((int *)&hud->text, 4);
    PopupDialog *dialog = (PopupDialog *)&hud->dialog;
    if (text) {
        PopupDialog_SetNoPause(dialog, 1);
        PopupDialog_SetMode(dialog, 4);
        PopupDialog_SetText(dialog, text, 0);
        PopupDialog_Update((SvtSelect *)dialog);
        Sound_PlaySeIndex(g_Sound, 0x1E, volume, 0, 0x7F, 0x40);
    }
}

struct GetDialogResultView {
    char pad0[0x6E0];
    int dialogState;
    int dialogChoice;
};

int BattleHud_GetDialogResult(BattleHud *battleHudView)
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

void BattleHud_DrawUnitPanels(BattleHud *hud)
{
    for (int i = 0; i < 2; i++)
        BattleHud_DrawUnitPanel(hud, i);
}

void BattleHud_DrawItemList(BattleHud *hud)
{
    Pos3W v(0, 0, 0);
    Color c;
    Layout_ReadPartPosColor(&hud->supportLayout, 4, (Vec4 *)&v, (LayoutColor *)&c);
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
    LayoutRes_Load(s_battle_interface_result_all_00_dat, 0x7D4, (int)1);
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
    Layout_ShowPartNamed(&hud->helpLayout, (const char *)(&s_damage_pc), 0);
    Layout_ShowPartNamed(&hud->helpLayout, (const char *)(&s_damage_enm), 0);
    Layout_ShowPartNamed(&hud->helpLayout, (const char *)(&s_log_pc_bg), 0);
    Layout_ShowPartNamed(&hud->helpLayout, (const char *)(&s_log_enm_bg), 0);
    Layout_ShowPartNamed(&hud->helpLayout, (const char *)(&s_cmd_pc_00), 0);
    Layout_ShowPartNamed(&hud->helpLayout, (const char *)(&s_cmd_enm_00), 0);
}

void BattleHud_EndLevelUp(BattleHud *hud)
{
    int changed;
    int v;
    Layout *layout;
    hud->resultState = 3;
    {
        int on = 1;
        Sound_PlaySeIndex(g_Sound, 0x20, on, 0, 0x7F, 0x40);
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
            hud->supportFlags |= HUD_NEW_SKILL_SOUND_WAITS;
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

void BattleHud_DrawUnitName(BattleUnit *view, int which, int pri)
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

inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_Update(BattleHud *hud)
{
    g_HudMpDrain = 0.0f;
    if (hud->cmdPanelKind != -1) {
        if (Battle_ShowsTurnLimit()) {
            Battle *battle = Battle_Get();
            if (hud->cmdPanelKind == 3 && hud->cmdLayout.motion == 3 && Layout_IsMotionStop(&hud->cmdLayout) &&
                hud->cmdPanelFlags == 0 && hud->cmdPanelOpen)
                hud->cmdPanelOpen = false;
            if (!(hud->supportFlags & HUD_TURN_LIMIT_SOUND_PLAYED)) {
                if (hud->resultTimer >= 13) {
                    Se(0x22, true);
                    hud->resultTimer = 0;
                    hud->supportFlags |= HUD_TURN_LIMIT_SOUND_PLAYED;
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
    if (hud->supportFlags & HUD_SUPPORT_OPEN)
        BattleHud_UpdateSupport(hud);
    Battle *battle = Battle_Get();
    if (battle && battle->GetSide(0)->mpUsed > 0 && hud->cmdPanelKind != 3) {
        g_HudMpDrain += (Chara_GetMpPercent((*battle->units)->actor)) - BattleUnit_MpPercent(0);
    }
    if (hud->cmdPanelFlags & HUD_CMD_PANEL_MOTION_PLAYS)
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
        if (hud->supportFlags & HUD_SUPPORT_OPEN)
            BattleHud_DrawSupport(hud);
        if (hud->cmdPanelFlags & HUD_CMD_PANEL_MOTION_PLAYS)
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
    LayoutRes_Load(path, 0x7DA, (int)1);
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
    Actor *ch;
    if (u0 && (ch = u0->actor))
        id = ch->id;
    CharaId_GetVsImage(id, ids);
    if (ids[0] != -1)
        Layout_SetPartNamed(&hud->vsLayout, s_name_00, ids[0]);
    BattleUnit *u3 = At(battle->units, 3);
    int a = -1, as = -1;

    if (u3 && (u3->actor)) {
        a = u3->actor->id;
        as = u3->actor->charaId;
    }
    BattleUnit *u1 = At(battle->units, 1);
    int c = -1, cs = -1;
    if (u1 && (u1->actor)) {
        c = u1->actor->id;
        cs = u1->actor->charaId;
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
        BattleSideCopy a = Battle_GetSide(0);
        int id = a.cmd[turn];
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
        BattleSideCopy b = Battle_GetSide(1);
        int id2 = b.cmd[turn];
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
                if (hud->cmdPanelFlags & HUD_CMD_PANEL_MOTION_REQUESTED) {
                    hud->cmdPanelFlags &= ~HUD_CMD_PANEL_MOTION_REQUESTED;
                    hud->cmdPanelFlags |= HUD_CMD_PANEL_MOTION_PLAYS;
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
                        g_CmdPanelFrame = 0;
                    } else
                        hud->cmdPanelFlags = 0;
                } else if (hud->cmdPanelFlags & HUD_CMD_PANEL_MOTION_PLAYS) {
                    if (g_CmdPanelFrame == 0x62)
                        Play(0x77, false);
                    if (Layout_IsMotionStop(&hud->l3C0))
                        hud->cmdPanelFlags = 0;
                    g_CmdPanelFrame++;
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

void BattleHud_DrawLog(BattleHud *hud)
{
    float ang = 0.0f;
    Vec2A sc;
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
            Vec2A p0, p1;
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
            Layout_GetPartPos(&hud->helpLayout, a, (Vec2 *)&p0);
            Layout_GetPartPos(&hud->helpLayout, b, (Vec2 *)&p1);
            c0 = Layout_GetPartColor(&hud->helpLayout, c);
            c1 = Layout_GetPartColor(&hud->helpLayout, d);
            BattleHud_DrawSprite(p1.x, p1.y, 1.0f, 1.0f, ang, c1.word, 0, 0, tl, 0, 12, 1, true);
            BattleHud_DrawSprite(p0.x, p0.y, 1.0f, 1.0f, ang, c0.word, 0, 0, tr, 0, 12, on, true);
        }
    }
}

inline bool AnyN(BattleUnit *unit)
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

inline bool K1(const BattleUnit *unit, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&unit->effects[n], q, r);
}

void BattleHud_DrawStatusIcons(BattleHud *hud, int who)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    BattleUnit *unit = battle->GetUnit(who);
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
        k = hud->supportFlags & HUD_SUPPORT_OPEN;
        x = (int)fx;
        y = (int)fy;
    } else {
        Layout_ReadPartPos3((Layout *)hud, Layout_FindPart((Layout *)hud, s_bst_icon_01), (Vec4 *)&pos);
        c = Layout_GetPartColorNamed((Layout *)hud, s_bst_icon_01);
        float fx = pos.x, fy = pos.y;
        k = hud->supportFlags & HUD_SUPPORT_OPEN;
        x = (int)fx;
        y = (int)fy;
    }
    int pri = k ? 14 : 12;
    int step = who == 0 ? 19 : -19;
    int cx = x;
    if (!unit)
        return;
    if (unit->GetAilmentFlags()) {
        int tex = -1;
        if (unit->HasAilment(1))
            tex = 0x1F4000D;
        else if (unit->HasAilment(2))
            tex = 0x1F4000E;
        else if (unit->HasAilment(4))
            tex = 0x1F40004;
        else if (unit->HasAilment(8))
            tex = 0x1F40005;
        else if (unit->HasAilment(0x20))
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
    BattleUnit *sd = ((BattleUnit *)battle->units);
    BattleUnit *hand = sd->master;
    if (!hand)
        return;
    Vec3A v;
    LayoutColor c;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Layout_ReadPartPosColor((Layout *)((char *)&hud->supportLayout), 4, (Vec4 *)&v, (LayoutColor *)&c);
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
        int sk = Master_GetEquipSkill(hand->actor, (int)((unsigned int)top + i), 0);
        if (sk != -1) {
            if (hud->supportKind[hud->supportRow] == i)
                col = (c.a << 24) | 0x48300D;
            if (!Skill_TryPayMp(sk, hand->actor, 0))
                col = (c.a << 24) | 0x969696;
            if (Skill_IsBlocked(sk))
                col = (c.a << 24) | 0x969696;
            BattleHud_DrawSprite(
                icon.x, icon.y + (float)(i * 21), 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1090020, 0, 15, true, true);
            BattleHud_DrawSkillRow((int)ic.x, (int)ic.y, (int)name.x, (int)name.y, (int)cost.x, (int)cost.y, sk, col, i,
                hand->actor, hud->supportKind[hud->supportRow] == i, c.word);
            none = 0;
        }
    }
    if (none) {
        g_BattleHelpVisible = 1;
        (*(Flags *)&g_BattleHelpMode).v = 0;
        (*(Flags *)&g_BattleHelpMode).b.k = 16;
    }
    Layout_ReadPartPosColor((Layout *)((char *)&hud->supportLayout), 0, (Vec4 *)&v, (LayoutColor *)&c);
    Actor *actor = hand->actor;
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

LayoutColor BattleHud_GetCmdColor(BattleHud *hud, int index, int alpha)
{
    LayoutColor color;
    color.rgba[0] = 255;
    color.rgba[1] = 255;
    color.rgba[2] = 255;
    color.rgba[3] = alpha;
    switch (index) {
    case 0:
        color.rgba[0] = 41;
        color.rgba[1] = 41;
        color.rgba[2] = 41;
        break;
    case 1:
        color.rgba[0] = 6;
        color.rgba[2] = 172;
        break;
    case 2:
        color.rgba[0] = 186;
        color.rgba[1] = 22;
        color.rgba[2] = 0;
        break;
    case 3:
        color.rgba[1] = 159;
        color.rgba[2] = 31;
        break;
    case 4:
        color.rgba[0] = 41;
        color.rgba[1] = 41;
        color.rgba[2] = 41;
        break;
    case 5:
        color.rgba[0] = 105;
        color.rgba[1] = 105;
        color.rgba[2] = 105;
        break;
    case 6:
        color.rgba[0] = 183;
        color.rgba[1] = 0;
        color.rgba[2] = 253;
        break;
    case 7:
        color.rgba[0] = 253;
        color.rgba[1] = 217;
        color.rgba[2] = 0;
        break;
    case 8:
        color.rgba[0] = 41;
        color.rgba[1] = 41;
        color.rgba[2] = 41;
        break;
    }
    return color;
}

int BattleHud_DrawSprite(float x, float y, float sx, float sy, float angle, unsigned color, int a, int b, int id,
    int layer, int priority, unsigned char right, unsigned char down)
{
    TexRef *sprite = (TexRef *)TexBank_GetImage(id);
    if (!sprite)
        return 0;
    int dx, dy;
    dx = right ? sprite->halfWidth : (int)(0u - sprite->halfWidth);
    dy = down ? sprite->halfHeight : (int)(0u - sprite->halfHeight);
    return Gfx_DrawSprite((int)(x + dx), (int)(y + dy), sx, sy, angle, color, a, b, id, layer, priority);
}

BattleHud *BattleHud_Init(BattleHud *hud)

{
    Layout_Init((Layout *)hud);
    Layout_Init(&hud->supportLayout);
    __vec_new(hud->damageLayouts, 2, 0x60, Layout_Init);
    Layout_Init(&hud->resultLayout);
    Layout_Init(&hud->evenLayout);
    __vec_new(hud->recoveryLayouts, 2, 0x60, Layout_Init);
    Layout_Init(&hud->turnLimitLayout);
    Layout_Init(&hud->vsLayout);
    Layout_Init(&hud->l3C0);
    Layout_Init(&hud->l420);
    Layout_Init(&hud->helpLayout);
    __vec_new(hud->damageSurfaces, 2, 0x50, Surface_Ctor);
    FadeRect_Ctor((FadeRect *)hud->resultFade, 0xc0000000, 5, 0, 0);
    FadeRect_Ctor((FadeRect *)hud->messageFade, 0xc0000000, 2, 0, 0);
    PopupDialog_Ctor((PopupDialog *)hud->dialog);
    FileBuf_Ctor((FileRef *)hud->text);
    HudHelp_Ctor((HudHelp *)&hud->helpFrame);
    HudText_Ctor(&hud->message);
    hud->f858 = 0;
    hud->f854 = 0;
    hud->resultMoney = 0;
    hud->resultExp = 0;
    hud->resultLevel = 0;
    hud->dropItem = -1;
    hud->dropCategory = -1;
    Layout_Ctor(&hud->indicator);
    ScrollBar_Ctor(&hud->scrollBar);
    __vec_new(hud->scrollStates, 3, 0x40, ScrollBarState_Init);
    BattleHud_LoadFiles(hud);
    return hud;
}

Pos2W BattleHud_GetMarkerPos(BattleHud *hud, HudMarker marker)
{
    Vec3A pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Vec3A *position = &pos;
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit *unit = Battle_UnitAt(battle->units, marker.unit);
        if (unit)
            BattleHud_ProjectBone((int)hud, unit, marker.x, marker.y, marker.z, (Vec3W *)position);
    }
    int x = (int)pos.x;
    int y = (int)pos.y;
    BattleHud_ClampPos(&x, &y);
    Pos2W point;
    point.x = (float)x;
    point.y = (float)y;
    return point;
}

inline void SetPos(Layout *layout, const Pos2W &v)
{
    Pos2W *pos = (Pos2W *)&layout->pos;
    *pos = v;
}

void BattleHud_UpdateDamage(BattleHud *hud)
{
    Pos2W pos;
    for (int i = 0; i < 2; i++) {
        if (hud->damageMarkers[i].on) {
            pos = BattleHud_GetMarkerPos(hud, hud->damageMarkers[i]);
            SetPos(&hud->damageLayouts[i], pos);
            if (Layout_IsMotionStop(&hud->damageLayouts[i]))
                hud->damageMarkers[i].on = 0;
            Layout_Update(&hud->damageLayouts[i]);
        }
        switch (i) {
        case 0:
            Pos2W a(135.0f, 256.0f);
            *(Pos2W *)&hud->damageSurfaces[i] = a;
            break;
        case 1:
            Pos2W b(290.0f, 256.0f);
            *(Pos2W *)&hud->damageSurfaces[i] = b;
            break;
        }
    }
}

template <class T> inline T Cl(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void BattleHud_UpdateRecovery(BattleHud *hud)
{
    Pos2W pos;
    for (int i = 0; i < 2; i++) {
        if (!hud->recoveryMarkers[i].on)
            continue;
        bool found = false;
        for (int j = 0; j < 2; j++)
            if (hud->damageMarkers[j].on && hud->recoveryMarkers[i].unit == hud->damageMarkers[j].unit)
                found = true;
        int off = 0;
        if (found)
            off = -20;
        hud->recoveryMarkers[i].z = off;
        pos = BattleHud_GetMarkerPos(hud, hud->recoveryMarkers[i]);
        SetPos(&hud->recoveryLayouts[i], pos);
        if (Layout_IsMotionStop(&hud->recoveryLayouts[i])) {
            if (hud->recoveryMarkers[i].next == -1) {
                hud->recoveryMarkers[i].on = 0;
            } else {
                hud->recoveryMarkers[i].next = Cl<int>(hud->recoveryMarkers[i].next, 0, 99999);
                Layout_PlayMotion(&hud->recoveryLayouts[i], 4, 1, 0);
                BattleHud_SetNumber(&hud->recoveryLayouts[i], hud->recoveryMarkers[i].next, 0x1090016);
                hud->recoveryMarkers[i].next = -1;
            }
        }
        Layout_Update(&hud->recoveryLayouts[i]);
    }
}

inline unsigned int PackColor(LayoutColor *c)
{
    unsigned int value = c->rgba[1] << 8 | c->rgba[0];
    value |= c->rgba[3] << 24;
    value |= c->rgba[2] << 16;
    return value;
}

void BattleHud_DrawResultRow(BattleHud *hud, int *values, int kind)
{
    Pos3 p(0.0f, 0.0f, 0.0f);
    LayoutColor d;
    int part[2];
    int i;
    if (kind == 0) {
        part[0] = g_ResultParts[23];
        part[1] = g_ResultParts[27];
    } else if (kind == 1) {
        part[0] = g_ResultParts[24];
        part[1] = g_ResultParts[28];
    } else if (kind == 2) {
        part[0] = g_ResultParts[25];
        part[1] = g_ResultParts[29];
    } else if (kind == 3) {
        part[0] = g_ResultParts[26];
        part[1] = g_ResultParts[30];
    }
    for (i = 0; i < 2; i++) {
        Layout_ReadPartPos3(&hud->resultLayout, part[i], (Vec4 *)&p);
        d = Layout_GetPartColor(&hud->resultLayout, part[i]);
        BattleHud_DrawFiveDigits(values[i], (int)p.x, (int)p.y, PackColor(&d), 0);
    }
}

void BattleHud_FillRect(
    unsigned int color, int texture, int mode, int priority, float x, float y, float width, float height)
{
    TexColorVertex quad[4];
    memset(quad, 0, sizeof(quad));
    quad[0].z = 0.0f;
    quad[1].z = 0.0f;
    quad[2].z = 0.0f;
    quad[3].z = 0.0f;
    for (int i = 0; i < 4; i++)
        quad[i].color = color;
    if (texture == -1) {
        quad[0].x = x;
        quad[0].y = y;
        quad[1].x = x + width;
        quad[1].y = y;
        quad[2].x = x;
        quad[2].y = y + height;
        quad[3].x = x + width;
        quad[3].y = y + height;
        Gfx_DrawPoly((TexColorVertex *)quad, 0.0f, 0.0f, mode, 0, texture, 0, priority);
    } else if (texture == 0x10003) {
        float step = 17.066668f;
        for (int i = 0; i < 15; i++) {
            float x = (float)(i * 32);
            quad[0].x = x;
            quad[0].y = 0.0f;
            quad[1].x = quad[0].x + 32.0f;
            quad[1].y = 0.0f;
            quad[2].x = x;
            quad[2].y = 272.0f;
            quad[3].x = quad[2].x + 32.0f;
            quad[3].y = 272.0f;
            float u = (float)i * step;
            quad[0].u = u;
            quad[0].v = 0.0f;
            quad[1].u = quad[0].u + step;
            quad[1].v = 0.0f;
            quad[2].u = u;
            quad[2].v = 128.0f;
            quad[3].u = quad[2].u + step;
            quad[3].v = 128.0f;
            Gfx_DrawPoly((TexColorVertex *)quad, 0.0f, 0.0f, mode, 0, texture, 0, priority);
        }
    }
}

struct LocalSurface {
    Pos2 pos;
    char p[0x10];
    LayoutColor col;
    char q[0x20];

    void Set(LayoutColor k) { col.word = k.word; }

    virtual ~LocalSurface();
    virtual void Draw();
};

struct Hud {
    void *L60() { return l60; }

    char p[0x60];
    char l60[0x420];
    char l480[0x60];
    LocalSurface surf[7];
    char q[0x10];
    HudHelp msg;
};

struct HelpNumber {
    int value;

    operator int() const { return value; }
};

inline int Digits(int n)
{
    return n >= 10000 ? 5 : n >= 1000 ? 4 : n >= 100 ? 3 : n >= 10 ? 2 : 1;
}

static inline void DrawHelpTexts(Hud *hud, Layout *l480, Layout *l60, const char *nm)
{
    if (hud->msg.frame >= 0 && hud->msg.kind != 2) {
        int part = Layout_FindPart(l480, (const char *)(int)(hud->msg.side == 0 ? s_skl_font_pc : s_skl_font_enm));
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(l480, part, (Vec2 *)&p);
        if (hud->msg.side == 1) {
            int tw = Text_Measure(g_BattleHelpText, 15, -1);
            p.x -= (float)tw;
            p.x += 15.0f;
        }
        LayoutColor t = Layout_GetPartColor(l480, part);
        Text_DrawFormatted(
            p.x, p.y, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, g_BattleHelpText, 16, t.word, 0, 0x200000, 0, 14, 0, 0);
    }
    Layout_ShowPartNamed(l60, nm, false);
    if (g_BattleHelpMode & 2) {
        int part = Layout_FindPart(l60, s_help_font);
        LayoutColor t = Layout_GetPartColor(l60, part);
        int cv = t.word;
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(l60, part, (Vec2 *)&p);
        p.y += 8.0f;
        Text_DrawFormatted(
            p.x, p.y, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, g_BattleHelpText, 16, cv, 0, 0x200000, 0, 14, 0, 0);
        Layout_ShowPartNamed(l60, nm, true);
    }
}

void BattleHud_DrawHelp(void)
{
    Battle *battle = 0;
    battle = Battle_Get();
    if (!battle)
        return;
    Hud *hud = ((Hud *)battle->hud);
    if (!hud)
        return;
    Layout *l480 = (Layout *)hud->l480;
    LayoutColor c = Layout_GetPartColorNamed(l480, s_dmg_no);
    Pos3 at(240.0f, 248.0f, 0.0f);
    Layout *l60;
    const char *nm;
    bool on = g_BattleHelpVisible;
    l60 = (Layout *)hud->l60;
    nm = s_help_icon;
    if (g_BattleHelpVisible && !(g_BattleHelpMode & 2) && (g_BattleHelpMode & 8)) {
        int n = Digits(*(HelpNumber *)&g_BattleHelpValue);
        TexBank_GetImage(g_BattleHelpImage);
        float w = 19.0f;
        Pos2 p(at.x - (float)n * w * 0.5f, at.y);
        int d[5];
        bool on[5];
        for (int i = 0; i < 5; i++) {
            d[i] = 0;
            on[i] = false;
        }
        int stage = BattleHud_GetHelpKind();
        if (stage == 0 || stage == 6)
            c.a = 255;
        Digits_Split5(*(HelpNumber *)&g_BattleHelpValue, d);
        for (int i = 0; 5 > i; i++) {
            if (i == 0) {
                if (d[i] <= 0)
                    continue;
                on[i] = true;
            } else if (i == 4)
                on[i] = true;
            else {
                if (!on[i - 1] && d[i] <= 0)
                    continue;
                on[i] = true;
            }
            BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, d[i] + 0x1090002, 0, 14, true, true);
            p.x += w;
        }
        if (g_BattleHelpSide == 0) {
            LayoutColor t = Layout_GetPartColorNamed(l480, s_damage_pc);
            c.r = t.r;
            c.g = t.g;
            c.b = t.b;
            if (stage == 0 || stage == 6)
                c.a = 255;
        } else if (g_BattleHelpSide == 1) {
            LayoutColor t = Layout_GetPartColorNamed(l480, s_damage_enm);
            c.r = t.r;
            c.g = t.g;
            c.b = t.b;
            if (stage == 0 || stage == 6)
                c.a = 255;
        }
        int z = g_BattleHelpSide;
        LocalSurface *surface = &hud->surf[z];
        surface->col.word = c.word;
        hud->surf[z].Draw();
    }
    switch (hud->msg.frame) {
    case 0:
        Layout_ClearFlags(l480, g_LayoutHidden);
        Layout_PlayMotion(l480, 0x11, 1, 0);
        hud->msg.frame++;
        break;
    case 1:
        if (Layout_IsMotionStop(l480))
            hud->msg.frame++;
        break;
    case 2:
        HudHelp_Clear((HudHelp *)&hud->msg);
        Layout_SetFlags(l480, g_LayoutHidden);
        break;
    }
    DrawHelpTexts(hud, l480, l60, nm);
}

FORCE_INLINE void LoadLayoutsAndTextures(BattleHud *hud)
{
    LayoutRes_Load(s_battle_interface_btl_skill_window_dat, 0x7D1, 1);
    LayoutRes_Load(s_battle_interface_btl_dmg_00_dat, 0x7D2, 1);
    LayoutRes_Load(s_battle_interface_btl_dmg_01_dat, 0x7D3, 1);
    LayoutRes_Load(s_battle_interface_btl_even_dat, 0x7D5, 1);
    LayoutRes_Load(s_battle_interface_btl_hel_00_dat, 0x7D6, 1);
    LayoutRes_Load(s_battle_interface_btl_hel_01_dat, 0x7D7, 1);
    LayoutRes_Load(s_battle_interface_matrix_dir_02_dat, 0x7DB, 1);
    LayoutRes_Load(s_battle_interface_btl_brk_00_dat, 0x7DC, 1);
    LayoutRes_Load(s_battle_interface_btl_chain_dat, 0x7DD, 1);
    ResTable_Add(s_battle_interface_btl_menu_mob, 0x7D0);
    TexBank_Load((char *)s_battle_interface_btl_menu_txb, 0x1F4, 0);
    TexBank_Load((char *)s_battle_interface_matrix_dir_02_txb, 0x1F9, 0);
    FileBuf_Load((FileRef *)hud->text, (int)s_battle_interface_btl_msg_bin);
    Battle *battle = Battle_Get();
    if (battle && battle->turnLimit > 0) {
        LayoutRes_Load(s_battle_interface_btl_warning_00_dat, 0x7D8, 1);
        TexBank_Load((char *)s_battle_interface_btl_warning_00_txb, 0x1F6, 0);
    }
    Layout_Setup(&hud->cmdLayout, 0x7D0, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->supportLayout, 0x7D1, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->damageLayouts[0], 0x7D2, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->damageLayouts[1], 0x7D3, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->evenLayout, 0x7D5, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->recoveryLayouts[0], 0x7D6, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->recoveryLayouts[1], 0x7D7, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->l3C0, 0x7DB, 0x7D0, 0x1F9, 1, 1);
    Layout_Setup(&hud->l420, 0x7DC, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&hud->l420, g_LayoutHidden);
    Layout_Setup(&hud->helpLayout, 0x7DD, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&hud->helpLayout, g_LayoutHidden);
    Layout_SetPartNamed(&hud->supportLayout, s_help_icon, 0x1340011);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_shar_32x32_07, 13);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_fgt_00, 14);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_fgt_01, 14);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_fgt_02, 14);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_01, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_02, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_03, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_04, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_05, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_06, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg01, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg02, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg03, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg04, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg05, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg06, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_sign_00, 7);
    Layout_ShowPartNamed(&hud->helpLayout, s_damage_pc, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_damage_enm, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
    for (int xi = 0; xi < 2; xi++) {
        Surface *surface = (Surface *)&hud->damageSurfaces[xi];
        surface->priority = 7;
        surface->enabled = 1;
        Surface_SetResource(surface, 0x1F40096);
    }
    if (battle && battle->turnLimit > 0) {
        Layout_Setup(&hud->turnLimitLayout, 0x7D8, 0x7D0, 0x1F6, 1, 1);
        Layout_SetPriority(&hud->turnLimitLayout, 13);
        Layout_PlayMotion(&hud->turnLimitLayout, 9, 1, 0);
        Layout_Update(&hud->turnLimitLayout);
    }
    Layout_PlayMotion(&hud->supportLayout, 6, 1, 0);
    Layout_Update(&hud->supportLayout);
    for (int xi = 0; xi < 5; xi++)
        g_BattleHudCmdParts[xi] = Layout_FindPartIndex(&hud->cmdLayout, (const char *)g_BattleHudCmdPartNames[xi]);
}

void BattleHud_LoadFiles(BattleHud *hud)
{
    LayoutRes_Load(s_battle_interface_btl_menu_dat, 0x7D0, 1);
    LoadLayoutsAndTextures(hud);
    hud->cmdPanelKind = -1;
    hud->f71C = 0;
    hud->helpVisible = 0;
    hud->resultVisible = 0;
    hud->cmdPanelVisible = 0;
    int xi = 0;
    while (xi < 5) {
        hud->blinkOn[xi] = 0;
        hud->blinkTimer[xi] = 0.0f;
        xi++;
    }
    hud->supportFlags = 0;
    hud->evenVisible = 0;
    hud->resultState = -1;
    hud->vsStep = -1;
    hud->vsLoaded = 0;
    hud->cmdPanelFlags = 0;
    hud->logFadeFrame = 0;
    hud->logFadeState = -1;
    hud->turnCountVisible = 1;
    hud->cmdPanelRequest = 0;
    hud->newSkill = -1;
    hud->skillCount = ServantSkill_Count(0, 0);
    hud->levelUps = 0;
    Layout_ShowPart(&hud->cmdLayout, g_BattleHudCmdParts[0], false);
    Layout_ShowPart(&hud->cmdLayout, g_BattleHudCmdParts[1], false);
    Layout_ShowPart(&hud->cmdLayout, g_BattleHudCmdParts[2], false);
    hud->revealIndex = 0;
    hud->foeCmdCount = 0;
    hud->revealing = 0;
    hud->logLevel = -1;
    hud->logFrame = 0;
    hud->logId = -1;
    for (int xi = 0; xi < 2; xi++) {
        memset(&hud->damageMarkers[xi], 0, 32);
        memset(&hud->recoveryMarkers[xi], 0, 32);
        hud->logSlots[xi].kind = -1;
        hud->logSlots[xi].chain = -1;
        hud->logSlots[xi].time = 0;
        hud->logSlots[xi].state = -1;
        hud->logSlots[xi].once = 0;
        hud->logTurns[xi].id = -1;
        hud->logTurns[xi].state = 0;
        hud->logTurns[xi].time = 0;
    }
    for (int xi = 0; xi < 6; xi++) {
        hud->supportMarks[xi].on = 0;
        hud->supportMarks[xi].time = 0;
    }
    Layout_ShowPart(&hud->cmdLayout, 0x26, Battle_IsAutoBattle() == 0);
    Layout_SetPartNamed(&hud->cmdLayout, s_shar_32x32_01, 0x134000C);
    Layout_SetPartNamed(&hud->cmdLayout, s_shar_32x32_07, 0x134000C);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_01, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_02, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_03, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_04, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_05, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_06, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_01, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_02, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_03, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_04, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_05, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_06, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_csr_00, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_cdc_icon_pc, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_cdc_bg_pc, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_cdc_icon_enm, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_cdc_bg_enm, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_hp_gage_pc, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_mp_gage_pc, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_hp_gage_enm, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_skl_bg, 0x134000C);
    Layout_SetPartNamed(&hud->supportLayout, s_csr, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_icon, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_list_font, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_stock, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_mp, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_list_no_00, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_shar_32x32_00, 0x134000C);
    Layout_SetPartNamed(&hud->supportLayout, s_shar_32x32_01, 0x134000C);
    Layout_SetPartNamed(&hud->supportLayout, s_shar_32x32_02, 0x134000C);
    Layout_SetPartNamed(&hud->supportLayout, s_btl_spt_bg, 0x1090000);
    Layout_SetPart(&hud->evenLayout, 3, 0x134000C);
    Layout_SetPartNamed(&hud->helpLayout, s_skl_bg, 0x134000C);
    MenuIndicator_Init(&hud->indicator);
    Layout_SetLayer(&hud->indicator, 0);
    Layout_SetPriority(&hud->indicator, 15);
    g_ResultSe = -1;
    hud->resultTimer = 0;
}

inline float Get(const Pos2 *self)
{
    const Pos2 *o = self;
    return o->x;
}

inline int Val(const Pos2 *self, int up, float lo, float hi)
{
    int r;
    if (up)
        r = (int)(Get(self) * (hi - lo) + lo);
    else
        r = (int)(Get(self) * (lo - hi) + hi);
    return r;
}

inline BattleSide *Sides(Battle *self)
{
    return self->side;
}

inline BattleUnit *Get(const Battle *self, int i)
{
    return (i < 0 || i >= 4) ? 0 : self->units[i];
}

inline int Turn(const Battle *self)
{
    return self->actionIdx;
}

inline const ActionSource &RA(const Battle *self, int i)
{
    return *(const ActionSource *)((const char *)self + 0x200 + i * 0x10C);
}

struct MsgTable {
    int a[5];
};

struct MsgTail {
    int a[3];
    int v[2];
};

inline int IH(const BattleSide *side, int k, int i)
{
    return side[k].cmd[i];
}

inline unsigned char II(const BattleSide *side, int k, int i)
{
    return side[k].used[i];
}

inline unsigned char IU(const BattleSide *side, int k, int i)
{
    return side[k].paralyzed[i];
}

inline int TyP(const ActionSource *actor)
{
    return actor->kind;
}

inline ActionSource Vp(const ActionSource *actor)
{
    return *actor;
}

static inline void ClearCmdParts(BattleHud *hud, Pos3 &pos, LayoutColor &col, BattleUnit *unit)
{
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed((Layout *)hud, g_PlayerCmdIconParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed((Layout *)hud, g_PlayerCmdParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed((Layout *)hud, g_EnemyCmdParts[i], -1);
    int idx = hud->lastActionIdx;
    if (idx < 0)
        idx = 0;
    else if (idx >= sizeof(g_CmdPanelCountImages) / sizeof(g_CmdPanelCountImages[0]))
        idx = 5;
    Layout_SetPartNamed((Layout *)hud, s_btl_no_03_00, g_CmdPanelCountImages[idx]);
    Layout_ReadPartPosColor((Layout *)hud, ((MsgTable *)g_BattleHudCmdParts)->a[4], (Vec4 *)&pos, &col);
    if (unit && unit->HasStatus(3))
        BattleHud_DrawSprite(pos.x - 109.0f, pos.y + 55.0f, 1.0f, 1.0f, 0.0f, col.a << 24 | 0xFFFFFF, 0x100, 0,
            0x1F400AB, 0, 12, true, true);
}

static inline void ColorEnemyCmd(BattleHud *hud, int n, int res, LayoutColor &c)
{
    c = Layout_GetPartColorNamed((Layout *)hud, g_EnemyCmdBgParts[n]);
    if (res == 0)
        c = BattleHud_GetCmdColor(hud, 2, c.a);
    else if (res == 1)
        c = BattleHud_GetCmdColor(hud, 1, c.a);
    else if (res == 2)
        c = BattleHud_GetCmdColor(hud, 3, c.a);
    else
        c = BattleHud_GetCmdColor(hud, 4, c.a);
    Layout_SetPartColorNamed((Layout *)hud, g_EnemyCmdBgParts[n], c);
}

static inline void ColorPlayerCmd(BattleHud *hud, int n, int res, LayoutColor &c)
{
    c = Layout_GetPartColorNamed((Layout *)hud, g_PlayerCmdBgParts[n]);
    if (res == 0)
        c = BattleHud_GetCmdColor(hud, 1, c.a);
    else if (res == 1)
        c = BattleHud_GetCmdColor(hud, 2, c.a);
    else if (res == 2)
        c = BattleHud_GetCmdColor(hud, 3, c.a);
    else
        c = BattleHud_GetCmdColor(hud, 4, c.a);
    Layout_SetPartColorNamed((Layout *)hud, g_PlayerCmdBgParts[n], c);
}

extern void BattleHud_DrawCmdPanel(BattleHud *hud)
{
    Pos3 pos;
    LayoutColor col;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Layout_ReadPartPosColor(
        (Layout *)hud, ((const MsgTail *)((MsgTable *)g_BattleHudCmdParts))->v[0], (Vec4 *)&pos, &col);
    Battle *b = Battle_Get();
    if (!b)
        return;
    BattleUnit *unit = Battle_GetPlayerUnit(0);
    if (!unit)
        return;
    bool tg = unit->HasStatus(3);
    Layout_ShowPartNamed((Layout *)hud, s_seal_02, tg);
    BattleSide *side = Sides(b);
    Pos3 base;
    Pos3 *bp = &base;
    base.x = 0.0f;
    base.y = 0.0f;
    for (int i = 0; i < 3; i++) {
        bool on = false, fl = false;
        if (i == 0) {
            on = side[0].pickedCmd == 1;
            if (unit) {
                fl = unit->HasStatus(1);
                Layout_ShowPartNamed((Layout *)hud, s_seal_01_01, fl);
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, g_CmdPanelIcon00Part), (Vec2 *)&p);
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)hud, g_CmdPanelIcon00Part);
                BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F4002E, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed((Layout *)hud, s_btl_slt_08, 0x1F4006D);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x - 32.0f;
                    base.y = q.y + 14.0f;
                }
            }
        } else if (i == 1) {
            on = side[0].pickedCmd == 2;
            if (unit) {
                fl = unit->HasStatus(0);
                Layout_ShowPartNamed((Layout *)hud, s_seal_01_02, fl);
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, g_CmdPanelIcon02Part), (Vec2 *)&p);
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)hud, g_CmdPanelIcon02Part);
                BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F40030, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed((Layout *)hud, s_btl_slt_08, 0x1F4006F);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x - 1.0f;
                    base.y = q.y - 31.0f;
                }
            }
        } else if (i == 2) {
            on = side[0].pickedCmd == 3;
            if (unit) {
                fl = unit->HasStatus(2);
                Layout_ShowPartNamed((Layout *)hud, s_seal_01_00, fl);
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, g_CmdPanelIcon01Part), (Vec2 *)&p);
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)hud, g_CmdPanelIcon01Part);
                BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F4002F, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed((Layout *)hud, s_btl_slt_08, 0x1F4006E);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x + 29.0f;
                    base.y = q.y + 14.0f;
                }
            }
        }
        if (on) {
            int al = Val(&(*(Pos2 *)&hud->blinkTimer[1]), hud->blinkOn[1], 0.0f, 255.0f);
            if (fl)
                BattleHud_DrawSprite(
                    base.x, base.y, 1.0f, 1.0f, 0.0f, al << 24 | 0xFF5D9C, 0x100, 0, 0x1F4006A, 0, 12, true, true);
            else
                BattleHud_DrawSprite(
                    base.x, base.y, 1.0f, 1.0f, 0.0f, al << 24 | 0x9196FF, 0x100, 0, 0x1F4006A, 0, 12, true, true);
        }
    }
    ClearCmdParts(hud, pos, col, unit);
    int cnt = 0;
    for (int n = 0; n < 6; n++) {
        BattleSide *sd = side;
        bool cur = n == Turn(b);
        bool ex;
        int hand[2];
        unsigned char hid[2];
        bool hit[2];
        bool miss[2];
        const ActionSource *q = 0;
        for (int k = 0; k < 2; k++) {
            hand[k] = IH(sd, k, n);
            hid[k] = k == 1 ? II(sd, k, n) : 0;
            hit[k] = false;
            miss[k] = false;
            ex = Battle_HasExtraSkillAt(b, n);
            if (sd[k].supportAction == n) {
                q = &RA(b, k);
                int ty = TyP(q);
                ActionSource act = Vp(q);
                if (ty == 0)
                    hit[k] = true;
                else if (ty == 1)
                    miss[k] = true;
            }
            if (hud->revealing && k == 1 && !hid[k]) {
                if (hud->revealIndex < cnt)
                    hid[k] = true;
                cnt++;
            }
        }
        const ActionSource *last = q;
        if (cur && !(hud->supportFlags & HUD_SUPPORT_OPEN) && BattleHud_IsCmdPanelReady(hud)) {
            Pos3 p;
            p.x = 0.0f;
            p.y = 0.0f;
            Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_btl_csr_00), (Vec2 *)&p);
            p.y += n * 32.0f;
            LayoutColor c;
            c = Layout_GetPartColorNamed((Layout *)hud, s_btl_csr_00);
            BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0x100, 0, 0x1F40022, 0, 0, true, true);
        }
        int res = 3;
        if (hand[0]) {
            if (hid[1])
                res = 4;
            else
                res = BattleCmd_IsSkill(hand[0]) || BattleCmd_IsSkill(hand[1]) ? 4 : Battle_JudgeCmds(b, hand);
        }
        for (int j = 0; j < 2; j++) {
            const int mark = 0x1F40005;
            BattleUnit *u = Get(b, j);
            BattleUnit *v = u;
            if (j == 0) {
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_cdc_icon_pc), (Vec2 *)&p);
                p.y += n * 32.0f;
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)hud, s_cdc_icon_pc);
                Pos3 q;
                q.x = 0.0f;
                q.y = 0.0f;
                Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_cdc_bg_pc), (Vec2 *)&q);
                q.y += n * 32.0f;
                LayoutColor d;
                d = Layout_GetPartColorNamed((Layout *)hud, s_cdc_bg_pc);
                if (miss[j]) {
                    BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, d.word, 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F4001B, 0, 12, true, true);
                } else if (hit[j]) {
                    BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, d.word, 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F4001C, 0, 12, true, true);
                }
            } else if (j == 1) {
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_cdc_icon_enm), (Vec2 *)&p);
                p.y += n * 32.0f;
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)hud, s_cdc_icon_enm);
                Pos3 q;
                q.x = 0.0f;
                q.y = 0.0f;
                Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_cdc_bg_enm), (Vec2 *)&q);
                q.y += n * 32.0f;
                LayoutColor d;
                d = Layout_GetPartColorNamed((Layout *)hud, s_cdc_bg_enm);
                if (miss[j]) {
                    BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, d.word, 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F4001B, 0, 12, true, true);
                } else if (hit[j]) {
                    BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, d.word, 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F4001C, 0, 12, true, true);
                } else if (ex) {
                    BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, d.word, 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F400CC, 0, 12, true, true);
                }
            }
            if (j == 0) {
                int tex = -1;
                LayoutColor c;
                c.word = 0;
                switch (res) {
                case 0:
                    c.r = 6;
                    c.g = 255;
                    c.b = 172;
                    tex = 0x1F40064;
                    break;
                case 1:
                    c.r = 6;
                    c.g = 255;
                    c.b = 172;
                    tex = 0x1F40065;
                    break;
                case 2:
                    c.r = 255;
                    c.g = 159;
                    c.b = 31;
                    tex = 0x1F40066;
                    break;
                }
                if (tex != -1) {
                    Pos3 p;
                    p.x = 0.0f;
                    p.y = 0.0f;
                    Layout_GetPartPos((Layout *)hud, Layout_FindPart((Layout *)hud, s_btl_sign_00), (Vec2 *)&p);
                    p.y += n * 32.0f;
                    LayoutColor t;
                    t = Layout_GetPartColorNamed((Layout *)hud, s_btl_sign_00);
                    c.a = t.a;
                    if (g_CmdPanelPriority == 0)
                        g_CmdPanelPriority = Layout_GetPartPriorityNamed((Layout *)hud, s_btl_sign_00);
                    BattleHud_DrawSprite(
                        p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, tex, 0, g_CmdPanelPriority, true, true);
                }
            }
            if (!hid[j] && BattleCmd_IsHougu(hand[j])) {
                if (j == 1) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)hud, g_EnemyCmdBgParts[n]);
                    c = BattleHud_GetCmdColor(hud, 7, c.a);
                    Layout_SetPartColorNamed((Layout *)hud, g_EnemyCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[n], 0x1F40032);
                    Layout_SetPartNamed((Layout *)hud, g_EnemyCmdParts[n], 0x1F40019);
                } else if (j == 0) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)hud, g_PlayerCmdBgParts[n]);
                    c = BattleHud_GetCmdColor(hud, 7, c.a);
                    Layout_SetPartColorNamed((Layout *)hud, g_PlayerCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)hud, g_PlayerCmdIconParts[n], 0x1F40032);
                    Layout_SetPartNamed((Layout *)hud, g_PlayerCmdParts[n], 0x1F40019);
                }
            } else if (!hid[j] && BattleCmd_IsSkill(hand[j])) {
                if (j == 1) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)hud, g_EnemyCmdBgParts[n]);
                    c = BattleHud_GetCmdColor(hud, 6, c.a);
                    Layout_SetPartColorNamed((Layout *)hud, g_EnemyCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[n], 0x1F40032);
                    Layout_SetPartNamed((Layout *)hud, g_EnemyCmdParts[n], 0x1F40018);
                } else if (j == 0) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)hud, g_PlayerCmdBgParts[n]);
                    c = BattleHud_GetCmdColor(hud, 6, c.a);
                    Layout_SetPartColorNamed((Layout *)hud, g_PlayerCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)hud, g_PlayerCmdIconParts[n], 0x1F40032);
                    Layout_SetPartNamed((Layout *)hud, g_PlayerCmdParts[n], 0x1F40018);
                }
            } else {
                if (j == 1) {
                    LayoutColor c;
                    ColorEnemyCmd(hud, n, res, c);
                    if (hid[1]) {
                        Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[n], 0x1F40045);
                        Layout_SetPartNamed((Layout *)hud, g_EnemyCmdParts[n], 0x1F400BB);
                    } else {
                        switch (hand[j]) {
                        case 0:
                            Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[n], 0x1F40035);
                            Layout_SetPartNamed((Layout *)hud, g_EnemyCmdParts[n], 0x1F4001A);
                            break;
                        case 3:
                            Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[n], 0x1F4002F);
                            Layout_SetPartNamed((Layout *)hud, g_EnemyCmdParts[n], 0x1F40016);
                            break;
                        case 1:
                            Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[n], 0x1F4002E);
                            Layout_SetPartNamed((Layout *)hud, g_EnemyCmdParts[n], 0x1F40015);
                            break;
                        case 2:
                            Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[n], 0x1F40030);
                            Layout_SetPartNamed((Layout *)hud, g_EnemyCmdParts[n], 0x1F40017);
                            break;
                        }
                    }
                } else if (j == 0) {
                    LayoutColor c;
                    ColorPlayerCmd(hud, n, res, c);
                    if (hid[0]) {
                        Layout_SetPartNamed((Layout *)hud, g_PlayerCmdIconParts[n], 0x1F40045);
                        Layout_SetPartNamed((Layout *)hud, g_PlayerCmdParts[n], 0x1F400BB);
                    } else {
                        switch (hand[j]) {
                        case 1:
                            Layout_SetPartNamed((Layout *)hud, g_PlayerCmdIconParts[n], 0x1F4002E);
                            Layout_SetPartNamed((Layout *)hud, g_PlayerCmdParts[n], 0x1F40015);
                            break;
                        case 3:
                            Layout_SetPartNamed((Layout *)hud, g_PlayerCmdIconParts[n], 0x1F4002F);
                            Layout_SetPartNamed((Layout *)hud, g_PlayerCmdParts[n], 0x1F40016);
                            break;
                        case 2:
                            Layout_SetPartNamed((Layout *)hud, g_PlayerCmdIconParts[n], 0x1F40030);
                            Layout_SetPartNamed((Layout *)hud, g_PlayerCmdParts[n], 0x1F40017);
                            break;
                        default:
                            Layout_SetPartNamed((Layout *)hud, g_PlayerCmdParts[n], 0x1F400BB);
                            break;
                        }
                    }
                }
            }
            if (IU(side, j, n) || (u && n < v->stunTurns)) {
                if (j == 1) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)hud, g_EnemyCmdBgParts[n]);
                    c = BattleHud_GetCmdColor(hud, 8, c.a);
                    Layout_SetPartColorNamed((Layout *)hud, g_EnemyCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)hud, g_EnemyCmdIconParts[n], mark);
                } else if (j == 0) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)hud, g_PlayerCmdBgParts[n]);
                    c = BattleHud_GetCmdColor(hud, 8, c.a);
                    Layout_SetPartColorNamed((Layout *)hud, g_PlayerCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)hud, g_PlayerCmdIconParts[n], mark);
                }
            }
        }
    }
}

inline int ClampInt(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void BattleHud_UpdateLog(BattleHud *hud)
{
    if (hud->logId != -1) {
        hud->logFrame++;
        hud->logFrame = ClampInt(hud->logFrame, 0, 4);
    }
    BattleHud_HideLogParts(hud);
    Layout_ShowPartNamed(&hud->helpLayout, s_log_pc_bg, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_log_enm_bg, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_00, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_01, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_00, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_01, true);
    for (int i = 0; i < 2; i++) {
        if (hud->logSlots[i].state != -1) {
            Layout_ClearFlags(&hud->helpLayout, g_LayoutHidden);
            int id = hud->logSlots[i].chain + 0x1F4005C;
            if (i == 0)
                Layout_SetPartNamed(&hud->helpLayout, s_chain_no_pc, id);
            else if (i == 1)
                Layout_SetPartNamed(&hud->helpLayout, s_chain_no_enm, id);
            Battle_GetActionIdx();
            BattleSideCopy a = Battle_GetSide(0);
            BattleSideCopy b = Battle_GetSide(1);
            if (hud->logSlots[i].state == 0) {
                Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 0);
                hud->logSlots[i].state = 4;
            } else if (hud->logSlots[i].state == 1) {
                if (!Layout_IsPlayingMotion(&hud->helpLayout, 0x11))
                    Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 0);
                hud->logSlots[i].state = 4;
            } else if (hud->logSlots[i].state == 2) {
                if (!Layout_IsPlayingMotion(&hud->helpLayout, 0x11))
                    Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 1);
                hud->logSlots[i].state = 5;
            } else if (hud->logSlots[i].state == 3) {
            } else if (hud->logSlots[i].state == 4) {
                if (Layout_IsMotionStop(&hud->helpLayout))
                    hud->logSlots[i].state = 3;
            } else if (hud->logSlots[i].state == 5) {
                if (Layout_IsMotionStop(&hud->helpLayout))
                    hud->logSlots[i].state = -1;
            }
        }
        if (hud->logTurns[i].id != -1) {
            if (hud->logTurns[i].state == 0) {
                if (++hud->logTurns[i].time > 5) {
                    hud->logTurns[i].state = 1;
                    hud->logTurns[i].time = 0;
                }
            } else if (hud->logTurns[i].state == 1) {
                if (++hud->logTurns[i].time > 19) {
                    hud->logTurns[i].state = 2;
                    hud->logTurns[i].time = 0;
                }
            } else if (hud->logTurns[i].state == 2) {
                if (++hud->logTurns[i].time > 3)
                    hud->logTurns[i].id = -1;
            }
        }
    }
}

inline void UseSupport(Battle *battle, int kind, int category, int item, int skill)
{
    int action = battle->actionIdx;
    battle->side[0].support.kind = kind;
    battle->side[0].support.category = category;
    battle->side[0].support.item = item;
    battle->side[0].support.skill = skill;
    battle->side[0].supportAction = action;
}

inline void SpendMp(Battle *battle, int mp)
{
    battle->side[0].mpUsed += mp;
}

inline void PickCmd(Battle *battle, int cmd, bool free)
{
    int action = battle->actionIdx;
    *(action + battle->side[0].freeCmds) = free;
    battle->side[0].cmd[battle->actionIdx] = cmd;
    if (++battle->actionIdx >= 6) {
        battle->actionIdx = 6;
        battle->side[0].pickedCmd = 0;
        BattleHud_OpenCmdPanel(battle->hud, 2, 1, 0, 1);
    }
}

inline bool IsPressed(int button)
{
    return g_Pad.btn[button].pressed == PAD_PRESSED;
}

inline void UpdateSupportPlay(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline BattleUnit *UpdateSupportAT(BattleUnit **p, int i)
{
    return p[i];
}

inline int AtI(int *p, int i)
{
    return p[i];
}

static inline void FindSkillSlotOfRow(BattleHud *battleHud, int rows, unsigned int &bj, const int act)
{
    for (int i = 0; i < rows; bj++) {
        int top = battleHud->supportCursor[battleHud->supportKind] - battleHud->supportRow[battleHud->supportKind];
        int id = -1;
        if (act)
            id = Chara_GetSkill((Actor *)act, top + bj, 1, 0);
        if (id != -1) {
            if (battleHud->supportRow[battleHud->supportKind] == i) {
                battleHud->supportSkillSlot = top + bj;
                break;
            }
            i += 1;
        }
    }
}

static inline void MoveSupportCursor(BattleHud *battleHud, const int &old)
{
    BattleHud_UpdateListCursor((void *)battleHud->supportKind, &battleHud->supportCursor[battleHud->supportKind],
        &battleHud->supportRow[battleHud->supportKind]);
    if (battleHud->supportKind == 0) {
        int rows = ClampInt(Battle_CountUnitSkills(0), 0, 6);
        unsigned int bj = 0;
        BattleUnit *unit = 0;
        Battle *battle = Battle_Get();
        if (battle)
            unit = UpdateSupportAT(battle->units, 0);
        const int act = unit ? (int)unit->actor : 0;
        FindSkillSlotOfRow(battleHud, rows, bj, act);
    }
    int last = BattleHud_CountSupport(battleHud->supportKind) - 1;
    int cur = battleHud->supportCursor[battleHud->supportKind];
    if (cur != old) {
        if (old < cur) {
            if (cur == last)
                ScrollBar_ToEnd(&battleHud->scrollBar);
            else
                ScrollBar_ScrollDown(&battleHud->scrollBar, 1);
        } else if (cur == 0)
            ScrollBar_ToTop(&battleHud->scrollBar);
        else
            ScrollBar_ScrollUp(&battleHud->scrollBar, 1);
    }
}

static inline void UpdateSupportLayout(BattleHud *battleHud)
{
    if (BattleHud_CountSupport(battleHud->supportKind) > 0) {
        Vec2A p;
        p.x = 0.0f;
        p.y = battleHud->supportRow[battleHud->supportKind] * 21;
        Layout_SetPartOffset(&battleHud->supportLayout, 2, (const Vec2 *)&p);
    }
    int ia = 0x1F40072;
    int ib = 0x1F400BA;
    if (battleHud->supportKind == 0) {
        ia = 0x1F40070;
        ib = 0x1F400B8;
    } else if (battleHud->supportKind == 1) {
        ia = 0x1F40071;
        ib = 0x1F400B9;
    }
    Layout_SetPartNamed(&battleHud->supportLayout, s_btl_spt_00, ia);
    Layout_SetPartNamed(&battleHud->supportLayout, s_btl_spt_01, ib);
    Layout_Update(&battleHud->supportLayout);
    MenuIndicator_Update(&battleHud->indicator);
    ScrollBar_Update(&battleHud->scrollBar);
}

static inline void CheckSupportCost(Battle *battle, int id, bool &over, int &cost, int &can)
{
    if (SkillData_Get04(id) == 3)
        can = Battle_CanUseHougu(0);
    if (can) {
        SpendMp(battle, -Battle_GetCmdMpCost(battle, 0, battle->actionIdx));
        if (BattleCmd_IsHougu(AtI(battle->side[0].cmd, battle->actionIdx)) && battle->side[0].houguCount > 0)
            battle->side[0].houguCount--;
    }
    if (BattleUnit_Mp(0) - cost < 0) {
        cost = 0;
        over = true;
    }
}

static inline void SwitchSupportKind(BattleHud *battleHud)
{
    if (IsPressed(PAD_L) || IsPressed(PAD_LEFT)) {
        if (--battleHud->supportKind < 0)
            battleHud->supportKind = 2;
    } else if (IsPressed(PAD_R) || IsPressed(PAD_RIGHT)) {
        if (++battleHud->supportKind >= 3)
            battleHud->supportKind = 0;
    }
    g_BattleHelpVisible = 0;
    UpdateSupportPlay(15, false);
}

void BattleHud_UpdateSupport(BattleHud *battleHud)
{
    g_HudMpDrain = 0.0f;
    int n = battleHud->supportKind;
    if (battleHud->supportLayout.motion == 6) {
        if (Layout_IsMotionStop(&battleHud->supportLayout)) {
            if (IsPressed(PAD_CROSS)) {
                Layout_PlayMotion(&battleHud->supportLayout, 7, 1, 0);
                Pad_Clear((PadRepeat *)&g_Pad);
                UpdateSupportPlay(5, true);
            } else if (IsPressed(PAD_L) || IsPressed(PAD_R) || IsPressed(PAD_LEFT) || IsPressed(PAD_RIGHT)) {
                ScrollBarState *old = &battleHud->scrollStates[n];
                SwitchSupportKind(battleHud);
                Vec2A p;
                p.x = 0.0f;
                p.y = battleHud->supportRow[battleHud->supportKind] * 21;
                Layout_SetPartOffset(&battleHud->supportLayout, 2, (const Vec2 *)&p);
                if (!battleHud->scrollStates[battleHud->supportKind].enabled) {
                    ScrollBarState t, r;
                    ScrollBarState_Assign(&r, &battleHud->scrollBar.current);
                    t = r;
                    *old = t;
                    ScrollBarState_Dtor(&t, 2);
                    int c = BattleHud_CountSupport(battleHud->supportKind);
                    ScrollBar_SetupEx(&battleHud->scrollBar, 126.0f, c * 21, 0xFF92C928, c, 0xFF293E00, 0, 14);
                } else {
                    ScrollBarState t, r;
                    ScrollBarState_Assign(&r, &battleHud->scrollBar.current);
                    t = r;
                    *old = t;
                    ScrollBarState_Dtor(&t, 2);
                    ScrollBarState_Copy(
                        &battleHud->scrollBar.current, &battleHud->scrollStates[battleHud->supportKind]);
                }
            } else if (IsPressed(PAD_CIRCLE)) {
                bool err = false, ok = false;
                if (BattleHud_CountSupport(battleHud->supportKind) > 0) {
                    bool done = false;
                    if (battleHud->supportKind == 0) {
                        Battle *battle = Battle_Get();
                        if (battle) {
                            BattleUnit *unit = UpdateSupportAT(battle->units, 0);
                            int id = Chara_GetSkill(unit->actor, battleHud->supportSkillSlot, 1, 0);
                            if (battleHud->supportCursor[battleHud->supportKind] != -1 && id != -1) {
                                bool over = false;
                                int cost = Skill_GetMpCost(id, unit->actor, false);
                                int can = 1;
                                CheckSupportCost(battle, id, over, cost, can);
                                if (can) {
                                    int kind = 0x20;
                                    if (SkillData_Get04(id) != 3)
                                        kind = BattleCmd_FromSkillSlot(battleHud->supportSkillSlot);
                                    PickCmd(battle, kind, over);
                                    done = true;
                                    SpendMp(battle, cost);
                                    g_SupportOpenHeld = 1;
                                    ok = true;
                                    if (SkillData_Get04(id) == 3)
                                        battle->side[0].houguCount++;
                                } else {
                                    err = true;
                                }
                            }
                        }
                    } else if (battleHud->supportKind == 1) {
                        Battle *battle = Battle_Get();
                        if (battle) {
                            BattleUnit *unit = UpdateSupportAT(battle->units, 2);
                            if (unit) {
                                int id = Master_GetEquipSkill(
                                    unit->actor, battleHud->supportCursor[battleHud->supportKind], 0);
                                if (id != -1 && Skill_TryPayMp(id, unit->actor, false) && !Skill_IsBlocked(id)) {
                                    UseSupport(battle, 1, -1, -1, id);
                                    done = true;
                                    ok = true;
                                } else {
                                    err = true;
                                }
                            }
                        }
                    } else if (battleHud->supportKind == 2) {
                        if (Flag_Get(FLAG_ITEMS_LOCKED)) {
                            err = true;
                        } else {
                            ItemParam *it = (ItemParam *)Item_GetOwnedInCategory(
                                battleHud->supportCursor[battleHud->supportKind], 0, 0);
                            if (it) {
                                Battle *battle = Battle_Get();
                                if (battle)
                                    UseSupport(battle, 0, it->category, it->id, -1);
                                done = true;
                                ok = true;
                            }
                        }
                    }
                    if (done) {
                        Layout_PlayMotion(&battleHud->supportLayout, 7, 1, 0);
                        Pad_Clear((PadRepeat *)&g_Pad);
                    }
                } else {
                    err = true;
                }
                if (ok)
                    UpdateSupportPlay(3, true);
                else if (err)
                    UpdateSupportPlay(7, true);
            } else {
                int old = battleHud->supportCursor[battleHud->supportKind];
                MoveSupportCursor(battleHud, old);
            }
        }
    } else if (battleHud->supportLayout.motion == 7) {
        if (Layout_IsMotionStop(&battleHud->supportLayout)) {
            BattleHud_OpenSupport(battleHud, false);
            for (int i = 0; i < 3; i++)
                battleHud->scrollStates[i].enabled = 0;
        }
    }
    UpdateSupportLayout(battleHud);
}

inline void Se(int id, bool ch, int vol)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, vol, 0x40);
}

void BattleHud_UpdateResult(BattleHud *hud)
{
    if (hud->resultPage == 0) {
        int ok = 0;
        int snd = 0;
        int st = hud->resultState;
        if (st == 0) {
            BattleHud_LoadResult(hud);
            hud->resultState = 1;
        } else if (st == 1) {
            if (!Layout_IsMotionStop(&hud->resultLayout))
                ok = 0;
            else {
                if (hud->resultFrame >= 10) {
                    hud->resultState = 2;
                    if (g_ResultHasMoney) {
                        snd = g_ResultHasMoney;
                        Money_Add(hud->resultMoney);
                    }
                } else
                    ok = 0;
                hud->resultFrame++;
            }
        } else if (st == 2)
            ok = 1;
        else if (st == 3) {
            if (!Layout_IsMotionStop(&hud->resultLayout))
                ok = 0;
            else {
                st = 2;
                hud->resultState = 2;
            }
        }
        if (hud->resultExp <= 0 || hud->resultLevel >= 99)
            ok = 0;
        if (hud->resultState >= 2 && (hud->resultExp <= 0 || hud->resultLevel >= 99))
            hud->resultState = hud->prevLevel == hud->resultLevel ? 4 : 5;
        if (hud->resultState != 0 && hud->resultState != 1 && hud->resultState != 4 && IsPressed(PAD_CIRCLE) &&
            hud->resultSkipped == 0 && hud->resultPage != 1 && ok) {
            hud->resultSkipped = 1;
            int moved = 0;
            do {
                if (Save_StepLevelUp(&hud->resultExp, &hud->resultLevel)) {
                    moved = 1;
                    BattleHud_CheckNewSkill(hud);
                }
            } while (hud->resultLevel < 99 && hud->resultExp > 0);
            if (moved)
                BattleHud_EndLevelUp(hud);
            else
                Se(8, true, 0x7F);
            ok = 0;
        }
        int done = 0;
        if (ok) {
            if (Save_StepLevelUp(&hud->resultExp, &hud->resultLevel)) {
                BattleHud_CheckNewSkill(hud);
                BattleHud_EndLevelUp(hud);
            }
            done = 1;
        }
        if (done && hud->resultState >= 2)
            Se(9, true, 0x40);
        if (snd) {
            g_ResultHasMoney = 0;
            Se(0xB, true, 0x40);
        }
    } else if (hud->resultPage == 1) {
        if (Layout_IsMotionStop(&hud->resultLayout))
            hud->resultState = 4;
    }
    FadeRect_Update((Rect *)hud->resultFade);
    Layout_Update(&hud->resultLayout);
    hud->blinkTimer[0] += 0.05f;
    if (hud->blinkTimer[0] > 1.0f) {
        *(bool *)&hud->blinkOn[0] ^= 1;
        hud->blinkTimer[0] = 0.0f;
    }
    CharaAssets_Update();
    if (hud->supportFlags & HUD_NEW_SKILL_SOUND_WAITS) {
        if (hud->resultTimer >= 18) {
            Se(0x4C, false, 0x7F);
            hud->supportFlags &= ~HUD_NEW_SKILL_SOUND_WAITS;
            hud->resultTimer = 0;
        } else
            hud->resultTimer++;
    }
}

inline BattleUnit *At(BattleUnit *battleUnit, int i)
{
    BattleUnit **p = ((BattleUnit **)&battleUnit->actor);
    return p[i];
}

struct Stat {
    int a, b;

    Stat() {}

    Stat(int x, int y)
    {
        a = x;
        b = y;
    }
};

inline float R1(const BattleHud *battleHud)
{
    if (g_Save.nextExp <= 0 || battleHud->resultState == 3 || battleHud->resultLevel >= 99)
        return 1.0f;
    int need = Level_GetNextExp(battleHud->resultLevel);
    int left = need - g_Save.nextExp;
    return left <= 0 ? 0.0f : (float)left / (float)need;
}

static inline void DrawParamPage(BattleHud *hud)
{
    if (hud->resultPage == 1) {
        Stat st;
        st.a = 0;
        st.b = 0;
        BattleHud_SetResultLevels(hud, hud->resultLevel, hud->prevLevel);
        st.a = hud->prevMasterMaxMp;
        st.b = 0;
        {
            Battle *battle = Battle_Get();
            if (battle)
                st.b = Chara_GetMaxMp(At((BattleUnit *)battle->units, 2)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 0);
        st.a = hud->prevMaxHp;
        st.b = 0;
        {
            Battle *battle = Battle_Get();
            if (battle)
                st.b = Chara_GetMaxHp(At((BattleUnit *)battle->units, 0)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 1);
        st.a = hud->prevMaxMp;
        st.b = 0;
        {
            Battle *battle = Battle_Get();
            if (battle)
                st.b = Chara_GetMaxMp(At((BattleUnit *)battle->units, 0)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 2);
        st.a = hud->oldParamPoints;
        st.b = g_Save.paramPoints;
        BattleHud_DrawResultRow(hud, (int *)&st, 3);
    }
}

FORCE_INLINE void DrawRewards(BattleHud *hud, Pos3 &p, Layout *layout, LayoutColor &c)
{
    BattleHud_DrawSevenDigits(hud->resultMoney, (int)p.x, (int)p.y, (c.a << 24) | 0xFFFFFF, 1);
    if (hud->dropCategory != -1 && hud->dropItem != -1) {
        char buf[0x100];
        int tex;
        ItemParam *it = (ItemParam *)Item_Find(hud->dropCategory, hud->dropItem);
        if (it) {
            tex = 0x1340006;
            sprintf(buf, s_fmt_s_2, it->name);
        } else {
            ItemParam *named = (ItemParam *)Equip_Find(hud->dropCategory, hud->dropItem);
            tex = 0x1340005;
            if (named)
                sprintf(buf, s_fmt_s_2, named->name);
            else
                sprintf(buf, s_not_an_item);
        }
        Layout_ShowPart(layout, g_ResultParts[11], true);
        Layout_ShowPart(layout, 0x18, true);
        Layout_ShowPart(layout, 0x19, true);
        Layout_SetPart(layout, g_ResultParts[11], tex);
        Layout_ReadPartPos3(layout, g_ResultParts[12], (Vec4 *)&p);
        c = Layout_GetPartColor(layout, g_ResultParts[12]);
        Text_Draw(p.x, p.y + 8.0f, 1.0f, 1.0f, 15, 15, buf, 0, (c.a << 24) | 0xFFFFFF, 0, 0x200000, 0, 13, 0, 0);
        if (g_ResultPhase == 0 && c.a >= 255) {
            int pp = 1;
            Sound_PlaySeIndex((Sound *)g_Sound, 0x17, pp, 0, 0x7F, 0x40);
            g_ResultPhase = -1;
        }
    } else {
        Layout_ShowPartNamed(layout, g_ResultPartNames[11], false);
        Layout_ShowPartNamed(layout, g_ResultPartNames[12], false);
        Layout_ShowPartNamed(layout, g_ResultPartNames[15], false);
        Layout_ShowPartNamed(layout, g_ResultPartNames[16], false);
        Layout_ShowPartNamed(layout, g_ResultPartNames[17], false);
    }
    if (hud->newSkill >= 0) {
        Layout_ShowPartNamed(layout, g_ResultPartNames[31], true);
        Layout_ShowPartNamed(layout, g_ResultPartNames[32], true);
        Layout_ShowPartNamed(layout, g_ResultPartNames[33], true);
        Layout_ShowPartNamed(layout, g_ResultPartNames[34], true);
        Layout_ShowPartNamed(layout, g_ResultPartNames[35], true);
        const char *nm = g_ResultPartNames[31];
        if (nm) {
            int tex = Skill_GetIcon(hud->newSkill);
            Pos2 q(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, nm), (Vec2 *)&q);
            LayoutColor t = Layout_GetPartColorNamed(layout, nm);
            BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, t.word, 0, 0, tex, 0, 13, true, true);
        }
        nm = g_ResultPartNames[32];
        if (nm) {
            const char *t = ChaData_Text0(hud->newSkill);
            if (t) {
                Pos2 at(0.0f, g_LayoutTextScale.y * 0.5f);
                Layout_DrawTextNamed(layout, nm, &g_LayoutTextScale, t, (const Vec2 *)&at, 0, 3, -1, 0);
            }
        }
    } else {
        Layout_ShowPartNamed(layout, g_ResultPartNames[31], false);
        Layout_ShowPartNamed(layout, g_ResultPartNames[32], false);
        Layout_ShowPartNamed(layout, g_ResultPartNames[33], false);
        Layout_ShowPartNamed(layout, g_ResultPartNames[34], false);
        Layout_ShowPartNamed(layout, g_ResultPartNames[35], false);
    }
    Layout_ShowPart(layout, g_ResultParts[14], false);
    Layout_ReadPartPos3(layout, g_ResultParts[14], (Vec4 *)&p);
    c = Layout_GetPartColor(layout, g_ResultParts[14]);
    float rate = R1(hud) * 86.0f;
    BattleHud_DrawImageRect((c.a << 24) | 0xFFF9C0, -1, 0, 0, 13, p.x, p.y, rate, 5.0f, 0.0f, 0.0f);
    DrawParamPage(hud);
}

void BattleHud_DrawResult(BattleHud *hud)
{
    if (hud->resultState <= 0)
        return;
    FadeRect_Draw((FadeRect *)hud->resultFade);
    Pos3 p(0.0f, 0.0f, 0.0f);
    BattleHud_SetResultLevels(hud, hud->resultLevel, hud->prevLevel);
    Layout *layout = &hud->resultLayout;
    Layout_ReadPartPos3(layout, g_ResultParts[4], (Vec4 *)&p);
    LayoutColor c = Layout_GetPartColor(layout, g_ResultParts[4]);
    char name[0x100];
    sprintf(name, s_fmt_s_s_2, g_Save.familyName, ((char *)&g_Save.givenName));
    Text_Draw(p.x - 8.0f, p.y, 1.0f, 1.0f, 15, 15, name, 0, (c.a << 24) | 0xFFFFFF, 0, 0x200000, 0, 13, 0, 0);
    int r = CharaAssets_GetPlayerImage();
    if (r != -1) {
        Layout_SetPartNamed(layout, g_ResultPartNames[0], r);
        if (hud->resultState == 3) {
            Layout_SetPartNamed(layout, g_ResultPartNames[1], r);
            Layout_ShowPartNamed(layout, g_ResultPartNames[1], true);
        } else
            Layout_ShowPartNamed(layout, g_ResultPartNames[1], false);
    } else
        Layout_ShowPartNamed(layout, g_ResultPartNames[1], false);
    r = CharaAssets_GetPartnerImage();
    if (r != -1) {
        Layout_SetPartNamed(layout, g_ResultPartNames[2], r);
        if (hud->resultState == 3) {
            Layout_SetPartNamed(layout, g_ResultPartNames[3], r);
            Layout_ShowPartNamed(layout, g_ResultPartNames[3], true);
        } else
            Layout_ShowPartNamed(layout, g_ResultPartNames[3], false);
    } else
        Layout_ShowPart(layout, g_ResultParts[3], false);
    Layout_ReadPartPos3(layout, g_ResultParts[9], (Vec4 *)&p);
    c = Layout_GetPartColor(layout, g_ResultParts[9]);
    BattleHud_DrawFiveDigits(g_Save.nextExp, (int)p.x, (int)p.y, (c.a << 24) | 0xFFFFFF, 0);
    Layout_ReadPartPos3(layout, g_ResultParts[10], (Vec4 *)&p);
    c = Layout_GetPartColor(layout, g_ResultParts[10]);
    BattleHud_DrawFiveDigits(hud->resultExp, (int)p.x, (int)p.y, (c.a << 24) | 0xFFFFFF, 1);
    Layout_ReadPartPos3(layout, g_ResultParts[7], (Vec4 *)&p);
    c = Layout_GetPartColor(layout, g_ResultParts[7]);
    BattleHud_DrawSevenDigits(g_Save.money, (int)p.x, (int)p.y, (c.a << 24) | (c.b << 16) | (c.g << 8) | c.r, 0);
    Layout_ReadPartPos3(layout, g_ResultParts[8], (Vec4 *)&p);
    c = Layout_GetPartColor(layout, g_ResultParts[8]);
    DrawRewards(hud, p, layout, c);
    if (hud->resultState == 4 || hud->resultState == 5) {
        Layout_ReadPartPos3(layout, g_ResultParts[13], (Vec4 *)&p);
        c = Layout_GetPartColor(layout, g_ResultParts[13]);
    }
    Layout_Draw(layout);
}

inline void SetAlpha(Layout *layout, LayoutColor color)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_SetPartAlpha(layout, i, color);
}

inline int ClampRows(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

static inline void DrawSupportOverlay(BattleHud *battleHud, const LayoutColor &c)
{
    if (BattleHud_CountSupport(battleHud->supportKind) <= 0) {
        Pos3 w(0.0f, 0.0f, 0.0f);
        LayoutColor d;
        Layout_ReadPartPosColor(&battleHud->supportLayout, 4, (Vec4 *)&w, &d);
        unsigned int k = (d.a << 24) | 0xFFFFFF;
        Text_DrawFormatted(w.x + 60.0f, w.y + 4.0f + 8.0f, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, "-NO DATA-", 16, k, 0,
            0x200000, 0, 14, 0, 0);
    }
    {
        Pos2 cur(0.0f, 0.0f);
        Layout_GetPartPos(&battleHud->supportLayout, Layout_FindPart(&battleHud->supportLayout, s_csr), (Vec2 *)&cur);
        cur.y += (float)(battleHud->supportRow[battleHud->supportKind] * 21);
        SetAlpha(&battleHud->indicator, c);
        (*(Pos2 *)&battleHud->indicator.pos) = cur;
    }
    MenuIndicator_Draw(&battleHud->indicator);
    if ((battleHud->supportKind == 0 || battleHud->supportKind == 2) &&
        BattleHud_CountSupport(battleHud->supportKind) >= 1) {
        Pos3 w(0.0f, 0.0f, 0.0f);
        LayoutColor d;
        Layout_ReadPartPosColor(&battleHud->supportLayout, 4, (Vec4 *)&w, &d);
        ScrollBar_SetAlpha(&battleHud->scrollBar, d.a);
        Pos2 q(0.0f, 0.0f);
        Layout_GetPartPos(
            &battleHud->supportLayout, Layout_FindPart(&battleHud->supportLayout, s_shar_32x32_02), (Vec2 *)&q);
        ScrollBar_SetPos(&battleHud->scrollBar, &q);
        ScrollBar_Draw(&battleHud->scrollBar);
    }
    Layout_Draw(&battleHud->supportLayout);
}

void BattleHud_DrawSupport(BattleHud *battleHud)
{
    BattleHud_FillRect(0xC8000000, -1, 0, 13, 0.0f, 0.0f, 480.0f, 272.0f);
    Pos3 v(0.0f, 0.0f, 0.0f);
    LayoutColor c;
    Layout_ReadPartPosColor(&battleHud->supportLayout, 4, (Vec4 *)&v, &c);
    Layout_SetPriority(&battleHud->supportLayout, 14);
    Layout_ShowPartNamed(&battleHud->supportLayout, s_shar_32x32_00, false);
    Layout_ShowPartNamed(&battleHud->supportLayout, s_mst_mpgage, false);
    Layout_ShowPartNamed(&battleHud->supportLayout, s_master_2, false);
    Layout_ShowPartNamed(&battleHud->supportLayout, s_mst_mp, false);
    if (0 == battleHud->supportKind) {
        BattleUnit *nd = 0;
        Battle *battle = 0;
        battle = Battle_Get();
        if (battle) {
            BattleUnit **units = battle->units;
            nd = units[0];
        }
        Actor *actor = 0;
        if (nd)
            actor = nd->actor;
        Actor *me = actor;
        Pos2 size(15.0f, 15.0f);
        Pos2 *ps = &size;
        Pos2 dum;
        int n = ClampRows(Battle_CountUnitSkills(0), 0, 6);
        int z = 0;
        bool empty = true;
        Pos2 p60(0.0f, 0.0f);
        Layout_GetPartPos(&battleHud->supportLayout, Layout_FindPart(&battleHud->supportLayout, s_mp), (Vec2 *)&p60);
        Pos2 p70(0.0f, 0.0f);
        Layout_GetPartPos(
            &battleHud->supportLayout, Layout_FindPart(&battleHud->supportLayout, s_list_no_00), (Vec2 *)&p70);
        Pos2 p80(0.0f, 0.0f);
        Layout_GetPartPos(&battleHud->supportLayout, Layout_FindPart(&battleHud->supportLayout, s_icon), (Vec2 *)&p80);
        Pos2 p90(0.0f, 0.0f);
        Layout_GetPartPos(
            &battleHud->supportLayout, Layout_FindPart(&battleHud->supportLayout, s_list_font), (Vec2 *)&p90);
        for (int i = 0; n > i; z++) {
            int top = battleHud->supportCursor[battleHud->supportKind] - battleHud->supportRow[battleHud->supportKind];
            int id = -1;
            if (actor)
                id = Chara_GetSkill(me, top + z, 1, 0);
            if (id == -1)
                continue;
            int col = (c.a << 24) | 0xF0F0F0, col2 = (c.a << 24) | 0xFFFFFF;
            int hp = BattleUnit_Mp(0);
            int cost = Skill_GetMpCost(id, me, false);
            if (battleHud->supportRow[battleHud->supportKind] == i)
                col = (c.a << 24) | 0x48300D;
            if (hp - cost < 0)
                col = (c.a << 24) | 0x6464E1;
            else if (SkillData_Get04(id) == 3 && !Battle_CanUseHougu(0)) {
                col2 = (c.a << 24) | 0x969696;
                col = col2;
            }
            BattleHud_DrawSprite(
                p60.x, p60.y + (float)(i * 21), 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1090020, 0, 15, true, true);
            BattleHud_DrawSkillRow((int)p80.x, (int)p80.y, (int)p90.x, (int)p90.y, (int)p70.x, (int)p70.y, id, col, i,
                me, battleHud->supportRow[battleHud->supportKind] == i, col2);
            i++;
            empty = false;
        }
        if (empty) {
            g_BattleHelpVisible = true;
            g_BattleHelpMode = 0;
            g_BattleHelpMode |= 0x10;
        }
    } else if (battleHud->supportKind == 1)
        BattleHud_DrawSkillList(battleHud);
    else
        BattleHud_DrawItemList(battleHud);
    DrawSupportOverlay(battleHud, c);
}
