#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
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
#ifdef CCC_PORT
#include "menu_pointer.h"
#ifdef CCC_PORT
#include "wide.h"
#endif
#endif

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
extern REF(const char) g_PlayerCmdIconParts[6];
extern REF(const char) g_PlayerCmdParts[6];
extern REF(const char) g_PlayerCmdBgParts[6];
extern REF(const char) g_EnemyCmdIconParts[6];
extern REF(const char) g_EnemyCmdParts[6];
extern REF(const char) g_EnemyCmdBgParts[6];
extern REF(const char) g_CmdPanelIcon00Part;
extern REF(const char) g_CmdPanelIcon02Part;
extern REF(const char) g_CmdPanelIcon01Part;
extern int g_CmdPanelPriority;
extern const char s_fmt_s_2[UNSIZED], s_fmt_d[UNSIZED], s_damage_pc[UNSIZED], s_damage_enm[UNSIZED],
    s_log_pc_bg[UNSIZED], s_log_enm_bg[UNSIZED], s_icon[UNSIZED], s_list_font[UNSIZED], s_list_no_00[UNSIZED],
    s_stock[UNSIZED], s_battle_interface_result_00_txb[UNSIZED], s_battle_interface_result_all_00_dat[UNSIZED],
    s_cmd_pc_00[UNSIZED], s_cmd_enm_00[UNSIZED], s_name_02[UNSIZED], s_btl_name_00[UNSIZED], s_btl_name_01[UNSIZED],
    s_act_no_00[UNSIZED], s_turn_no_00[UNSIZED], s_turn_no_01[UNSIZED], s_turn_name[UNSIZED],
    s_battle_interface_vs_btl_vs_dat[UNSIZED], s_battle_interface_vs_btl_vs_mob[UNSIZED],
    s_battle_interface_vs_btl_vs_txb[UNSIZED], s_shar_32x32_00[UNSIZED], s_name_00[UNSIZED], s_name_01[UNSIZED],
    s_tarot01_00[UNSIZED], s_tarot01_01[UNSIZED], s_tarot01_02[UNSIZED], s_chain_pc[UNSIZED], s_chain_no_pc[UNSIZED],
    s_chain_enm[UNSIZED], s_chain_no_enm[UNSIZED], s_cmd_pc_01[UNSIZED], s_cmd_enm_01[UNSIZED], s_bst_font_pc[UNSIZED],
    s_bst_icon_pc[UNSIZED], s_bst_font_enm[UNSIZED], s_bst_icon_enm[UNSIZED], s_bst_icon_00[UNSIZED],
    s_bst_icon_01[UNSIZED], s_mp[UNSIZED], s_master_2[UNSIZED], s_mst_mp[UNSIZED], s_mst_mpgage[UNSIZED],
    s_dmg_no[UNSIZED], s_help_icon[UNSIZED], s_skl_font_pc[UNSIZED], s_skl_font_enm[UNSIZED], s_help_font[UNSIZED],
    s_battle_interface_btl_menu_dat[UNSIZED], s_battle_interface_btl_skill_window_dat[UNSIZED],
    s_battle_interface_btl_dmg_00_dat[UNSIZED], s_battle_interface_btl_dmg_01_dat[UNSIZED],
    s_battle_interface_btl_even_dat[UNSIZED], s_battle_interface_btl_hel_00_dat[UNSIZED],
    s_battle_interface_btl_hel_01_dat[UNSIZED], s_battle_interface_matrix_dir_02_dat[UNSIZED],
    s_battle_interface_btl_brk_00_dat[UNSIZED], s_battle_interface_btl_chain_dat[UNSIZED],
    s_battle_interface_btl_menu_mob[UNSIZED], s_battle_interface_btl_menu_txb[UNSIZED],
    s_battle_interface_matrix_dir_02_txb[UNSIZED], s_battle_interface_btl_msg_bin[UNSIZED],
    s_battle_interface_btl_warning_00_dat[UNSIZED], s_battle_interface_btl_warning_00_txb[UNSIZED],
    s_shar_32x32_07[UNSIZED], s_btl_fgt_00[UNSIZED], s_btl_fgt_01[UNSIZED], s_btl_fgt_02[UNSIZED],
    s_btl_no_01_01[UNSIZED], s_btl_no_01_02[UNSIZED], s_btl_no_01_03[UNSIZED], s_btl_no_01_04[UNSIZED],
    s_btl_no_01_05[UNSIZED], s_btl_no_01_06[UNSIZED], s_btl_no_bg01[UNSIZED], s_btl_no_bg02[UNSIZED],
    s_btl_no_bg03[UNSIZED], s_btl_no_bg04[UNSIZED], s_btl_no_bg05[UNSIZED], s_btl_no_bg06[UNSIZED],
    s_btl_sign_00[UNSIZED], s_shar_32x32_01[UNSIZED], s_btl_cgrbg_00_01[UNSIZED], s_btl_cgrbg_00_02[UNSIZED],
    s_btl_cgrbg_00_03[UNSIZED], s_btl_cgrbg_00_04[UNSIZED], s_btl_cgrbg_00_05[UNSIZED], s_btl_cgrbg_00_06[UNSIZED],
    s_btl_cgrbg_01_01[UNSIZED], s_btl_cgrbg_01_02[UNSIZED], s_btl_cgrbg_01_03[UNSIZED], s_btl_cgrbg_01_04[UNSIZED],
    s_btl_cgrbg_01_05[UNSIZED], s_btl_cgrbg_01_06[UNSIZED], s_btl_csr_00[UNSIZED], s_cdc_icon_pc[UNSIZED],
    s_cdc_bg_pc[UNSIZED], s_cdc_icon_enm[UNSIZED], s_cdc_bg_enm[UNSIZED], s_hp_gage_pc[UNSIZED], s_mp_gage_pc[UNSIZED],
    s_hp_gage_enm[UNSIZED], s_skl_bg[UNSIZED], s_csr[UNSIZED], s_shar_32x32_02[UNSIZED], s_btl_spt_bg[UNSIZED],
    s_seal_02[UNSIZED], s_seal_01_01[UNSIZED], s_btl_slt_08[UNSIZED], s_btl_slt_01[UNSIZED], s_seal_01_02[UNSIZED],
    s_seal_01_00[UNSIZED], s_btl_no_03_00[UNSIZED], s_btl_spt_00[UNSIZED], s_btl_spt_01[UNSIZED], s_fmt_s_s_2[UNSIZED],
    s_not_an_item[UNSIZED];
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

int BattleHud_CountSupport(Addr k)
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
    return pad->btn[i].pressed == PAD_PRESSED || pad->btn[i].pressed == PAD_HELD;
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline void MarkListMoved()
{
    g_BattleHelpVisible = 0;
    g_BattleListFlags |= 1;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_UpdateListCursor(void *s, int *cur, int *top)
{
    int supportCount = BattleHud_CountSupport((Addr)s);
    int rows = Min(supportCount, 6);
    if (supportCount > 0) {
#ifdef CCC_PORT
        MenuPointer_ReportList(cur, *cur, supportCount, *top, rows);
#endif
        int old = *cur;
        if (!Held(&g_Pad, PAD_UP) && !Held(&g_Pad, PAD_DOWN))
            g_BattleListFlags &= ~1;
        if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, PAD_UP)) {
            --*cur;
            if (*cur < 0) {
                if (g_BattleListFlags & 1) {
                    *top = 0;
                    *cur = 0;
                } else {
                    *cur = supportCount - 1;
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
            MarkListMoved();
        } else if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, PAD_DOWN)) {
            ++*cur;
            if (*cur >= supportCount) {
                if (g_BattleListFlags & 1) {
                    *cur = supportCount - 1;
                    *top = rows - 1;
                } else {
                    *top = 0;
                    *cur = 0;
                }
            } else {
                ++*top;
                if (*cur >= supportCount - 1) {
                    *cur = supportCount - 1;
                    *top = rows - 1;
                } else if (*top >= rows - 1)
                    *top = rows - 2;
            }
            MarkListMoved();
        }
        if (*cur != old)
            Play(2, 1);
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

void BattleHud_DrawSkillRow(int iconX, int iconY, int nameX, int nameY, int costX, int costY, Addr skill,
    unsigned int color, int row, Actor *actor, unsigned char selected, unsigned int iconColor)
{
    int icon = Skill_GetIcon(skill);
    int offset = row * 21;
    BattleHud_DrawSprite(iconX, iconY + offset, 1.0f, 1.0f, 0.0f, iconColor, 0, 0, icon, 0, 15, 1, 1);
    Text_Draw(nameX, nameY + offset + 8, 1.0f, 1.0f, 15, 15, ChaData_Text0(skill), 16, color, 0, 0x200000, 0, 15, 0, 0);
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
            Layout_ShowPart(display, 4 - i, 1);
            Layout_SetPart(display, 4 - i, sprite);
        } else {
            Layout_ShowPart(display, 4 - i, 0);
        }
    }
}

void BattleHud_SetHitIcons(Layout *layout, unsigned int mask)
{
    int shown = 0;
    Layout_ShowPart(layout, 5, 0);
    Layout_ShowPart(layout, 6, 0);
    for (int i = 0; i < 18; ++i) {
        if (mask & (1u << i)) {
            int icon = g_HitIconImages[i];
            if (icon != -1) {
                int part = shown + 5;
                int image = icon;
                Layout_SetPart(layout, part, image);
                Layout_ShowPart(layout, part, 1);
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
            BattleSide *side = battle->side;
            hud->foeCmdCount = side[1].CountUnused();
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
            Layout_PlayMotion(&hud->cmdLayout, 5, restart, skip);
            break;
        case 1:
            Layout_PlayMotion(&hud->cmdLayout, 8, restart, skip);
            break;
        case 2:
            Layout_PlayMotion(&hud->cmdLayout, 2, restart, skip);
            if (skip)
                Layout_Update(&hud->cmdLayout);
            break;
        case 3:
            Layout_PlayMotion(&hud->cmdLayout, 3, restart, skip);
            hud->cmdPanelOpen = 1;
            break;
        }
        hud->cmdPanelVisible = 1;
        hud->helpVisible = 1;
    }
}

unsigned char BattleHud_IsCmdPanelReady(BattleHud *hud)
{
    int kind = hud->cmdPanelKind;
    if (kind == 0 || kind == 1) {
        int ready = 0;
        if (Layout_IsMotionStop(&hud->cmdLayout) && !hud->revealing)
            ready = 1;
        return ready;
    }
    return 1;
}

int BattleHud_IsCmdPanelDone(BattleHud *hud)
{
    volatile char unused;
    int done = 3;
    if (hud->cmdPanelKind != done)
        return 0;
    if (Layout_IsMotionStop(&hud->cmdLayout) == 0)
        return 0;
    return 1;
}

void BattleHud_OpenSupport(BattleHud *hud, bool on)
{
    if (on) {
        Layout_PlayMotion(&hud->supportLayout, 6, 1, 0);
        hud->supportFlags |= HUD_SUPPORT_OPEN;
        Play(0x1E, 1);
        int supportCount = BattleHud_CountSupport(0);
        ScrollBar_SetupEx(&hud->scrollBar, 126.0f, supportCount * 21, 0xFF92C928, supportCount, 0xFF293E00, 0, 14);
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

inline BattleUnit *At(REF(BattleUnit) * u, int i)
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
        Pos2W markerPos = BattleHud_GetMarkerPos(hud, hud->damageMarkers[side]);
        *(Pos2W *)&layout->pos = markerPos;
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
    hud->blinkOn[0] = 0;
    hud->blinkTimer[0] = 0;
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
        REF(BattleUnit) *units = battle->units;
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
        Sound_ReleaseSe((Addr)g_Sound, g_ResultSe, 5);
        g_ResultSe = -1;
    }
    FadeRect_FadeIn((FadeRect *)hud->resultFade);
}
}

inline bool IsZero(int v)
{
    return v == 0;
}

int BattleHud_UpdateResultEnd(BattleHud *hud)
{
    if (hud->resultState == 4) {
        Pad *pad = &g_Pad;
        if (IsZero(pad->btn[PAD_CIRCLE].pressed) || IsZero(pad->btn[PAD_CROSS].pressed)) {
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
        Pos2W markerPos = BattleHud_GetMarkerPos(hud, hud->recoveryMarkers[side]);
        *(Pos2W *)&layout->pos = markerPos;
        if (valid)
            BattleHud_SetNumber(layout, value, col);
        else
            for (int j = 0; j < 5; j++)
                Layout_ShowPart(layout, 4 - j, 0);
        BattleHud_SetHitIcons(layout, show);
    }
}

void BattleHud_ProjectBone(Addr unused, BattleUnit *battleUnit, int kind, int x, int y, Vec3W *out)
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

void BattleHud_SetHelpText(BattleHud *hud, const char *text, void *unused)
{
    if (text) {
        g_BattleHelpVisible = 1;
        g_BattleHelpMode = 0;
        sprintf(g_BattleHelpText, s_fmt_s_2, text);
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
        Layout_Update(&hud->vsLayout);
    }
}

void BattleHud_DrawVs(BattleHud *hud)
{
    if (hud->vsStep != -1) {
        Layout_Draw(&hud->vsLayout);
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

inline int ClampDamage(int v)
{
    return Clamp<int>(v, 0, 99999);
}

void BattleHud_ShowActionHelp(BattleHud *hud, BattleUnit *unit)
{
    int kind, value;
    g_BattleHelpVisible = 1;
    int *battleHelpMode = &g_BattleHelpMode;
    *battleHelpMode = 8;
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
    g_BattleHelpValue = ClampDamage(value);
    int on = 0;
    if (kind != 0 && kind != 2)
        on = 1;
    g_BattleHelpSide = on;
}

void BattleHud_ShowText(BattleHud *hud, Addr p1, int frames)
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
    const char *text = (const char *)Chunk_Find((int *)&hud->text, 4);
    PopupDialog *dialog = (PopupDialog *)&hud->dialog;
    if (text) {
        PopupDialog_SetNoPause(dialog, 1);
        PopupDialog_SetMode(dialog, 4);
        PopupDialog_SetText(dialog, text, 0);
        PopupDialog_Update((SvtSelect *)dialog);
        Play(0x1E, true);
    }
}

struct GetDialogResultView {
    char pad0[0x6E0];
    int dialogState;
    int dialogChoice;
};

int BattleHud_GetDialogResult(BattleHud *hud)
{
    GetDialogResultView *view = (GetDialogResultView *)hud;
    if (view->dialogState == 0) {
        if (view->dialogChoice != 0) {
            if (view->dialogChoice == 1)
                return -1;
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
    Pos3W listPos(0, 0, 0);
    Color listColor;
    Layout_ReadPartPosColor(&hud->supportLayout, 4, (Vec4 *)&listPos, (LayoutColor *)&listColor);
    Vec2Zero iconPos;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_icon), (Vec2 *)&iconPos);
    Vec2Zero namePos;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_font), (Vec2 *)&namePos);
    Vec2Zero countPos;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_no_00), (Vec2 *)&countPos);
    Vec2Zero stockPos;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_stock), (Vec2 *)&stockPos);
    int top = hud->supportKind[hud->supportCursor] - hud->supportKind[hud->supportRow];
    bool none = 1;
    for (int i = 0; i < 6; i++) {
        int count = 0;
        int color = listColor.a << 24 | 0xF0F0F0;
        if (hud->supportKind[hud->supportRow] == i)
            color = listColor.a << 24 | 0x48300D;
        if (Flag_Get(FLAG_ITEMS_LOCKED))
            color = listColor.a << 24 | 0x969696;
        void *item = Item_GetOwnedInCategory((int)((unsigned)top + i), 0, &count);
        if (item) {
            BattleHud_DrawItemRow(iconPos.x, iconPos.y, namePos.x, namePos.y, countPos.x, countPos.y, stockPos.x,
                stockPos.y, (Item *)item, i, hud->supportKind[hud->supportRow] == i, count, color, *(int *)&listColor);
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
        g_ResultParts[i] = Layout_FindPartIndex(&hud->resultLayout, g_ResultPartNames[i]);
    Layout_ShowPartNamed(&hud->resultLayout, g_ResultPartNames[18], 0);
    Layout_SetPart(&hud->resultLayout, 0, 0x134000B);
    Layout_SetPart(&hud->resultLayout, 0x3C, 0x1340042);
    Layout_SetPart(&hud->resultLayout, 0x3D, 0x1340042);
    Layout_ShowPart(&hud->resultLayout, 0x39, 0);
    Layout_PlayMotion(&hud->resultLayout, 0xE, 1, 0);
    Layout_Update(&hud->resultLayout);
}

void BattleHud_UpdateEven(BattleHud *hud)
{
    if (hud->evenVisible) {
        if (Layout_IsMotionStop(&hud->evenLayout))
            hud->evenVisible = 0;
        Layout_Update(&hud->evenLayout);
    }
}

void BattleHud_DrawEven(BattleHud *hud)
{
    if (hud->evenVisible)
        Layout_Draw(&hud->evenLayout);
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

struct LevelParts {
    REF(const char) secondTens;
    REF(const char) secondOnes;
    REF(const char) firstTens;
    REF(const char) firstOnes;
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
    LevelParts labels;
    labels.secondTens = g_ResultPartNames[19];
    labels.secondOnes = g_ResultPartNames[20];
    labels.firstTens = g_ResultPartNames[21];
    labels.firstOnes = g_ResultPartNames[22];
    BattleHud_SetTwoDigits(counter, first, labels.firstTens, labels.firstOnes);
    BattleHud_SetTwoDigits(counter, second, labels.secondTens, labels.secondOnes);
}

void BattleHud_SetTwoDigits(BattleHud *counter, int value, const char *tens, const char *ones)
{
    Layout *layout = &counter->resultLayout;
    LayoutColor color = Layout_GetPartColorNamed(layout, ones);
    int high = value / 10;
    Layout_SetPartNamed(layout, tens, 0x1340038 + high);
    LayoutColor highColor = color;
    if (high == 0) {
        highColor = Layout_GetPartColorNamed(layout, tens);
    }
    Layout_SetPartColorNamed(layout, tens, highColor);
    int low = value % 10;
    Layout_SetPartNamed(layout, ones, 0x1340038 + low);
    LayoutColor lowColor = color;
    if (low == 0) {
        lowColor = Layout_GetPartColorNamed(layout, ones);
    }
    Layout_SetPartColorNamed(layout, ones, lowColor);
}

void BattleHud_HideLogParts(BattleHud *hud)
{
    Layout_ShowPartNamed(&hud->helpLayout, s_damage_pc, 0);
    Layout_ShowPartNamed(&hud->helpLayout, s_damage_enm, 0);
    Layout_ShowPartNamed(&hud->helpLayout, s_log_pc_bg, 0);
    Layout_ShowPartNamed(&hud->helpLayout, s_log_enm_bg, 0);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_00, 0);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_00, 0);
}

void BattleHud_EndLevelUp(BattleHud *hud)
{
    int changed;
    int v;
    Layout *layout;
    hud->resultState = 3;
    Play(0x20, true);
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

// Where the name of an enemy is in the name texture.
#define ENEMY_NAME(kind, left, top)                                                                                    \
    case kind:                                                                                                         \
        x = left;                                                                                                      \
        y = top;                                                                                                       \
        break

#define NAME_AT(id, left, top)                                                                                         \
    case id:                                                                                                           \
        u = left;                                                                                                      \
        v = top;                                                                                                       \
        break;

void BattleHud_DrawUnitName(BattleUnit *view, int which, int pri)
{
    Pos3 pos;
    LayoutColor color;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    color.word = 0;
    Battle *battle = Battle_Get();
    int v = 0, u = 0, w = 80;
    if (battle) {
        if (which == 0) {
            Layout *layout = (Layout *)battle->hud;
            Layout_ReadPartPos3(layout, Layout_FindPart(layout, s_btl_name_00), (Vec4 *)&pos);
            color = Layout_GetPartColorNamed((Layout *)battle->hud, s_btl_name_00);
            u = 0;
            v = 0x30;
        } else if (which == 1) {
            Layout *layout = (Layout *)battle->hud;
            Layout_ReadPartPos3(layout, Layout_FindPart(layout, s_btl_name_01), (Vec4 *)&pos);
            color = Layout_GetPartColorNamed((Layout *)battle->hud, s_btl_name_01);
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
            ENEMY_NAME(0x3A, 0x00, 0x00);
            ENEMY_NAME(0x3C, 0x00, 0x10);
            ENEMY_NAME(0x3B, 0x00, 0x20);
            ENEMY_NAME(0x39, 0x00, 0x30);
            ENEMY_NAME(0x3D, 0x00, 0x40);
            ENEMY_NAME(0x3F, 0x00, 0x50);
            ENEMY_NAME(0x40, 0x00, 0x60);
            ENEMY_NAME(0x3E, 0x00, 0x70);
            ENEMY_NAME(0x42, 0x00, 0x80);
            ENEMY_NAME(0x44, 0x00, 0x90);
            ENEMY_NAME(0x45, 0x00, 0xA0);
            ENEMY_NAME(0x43, 0x00, 0xB0);
            ENEMY_NAME(0x47, 0x00, 0xC0);
            ENEMY_NAME(0x49, 0x00, 0xD0);
            ENEMY_NAME(0x4A, 0x00, 0xE0);
            ENEMY_NAME(0x48, 0x00, 0xF0);
            ENEMY_NAME(0x4C, 0x80, 0x00);
            ENEMY_NAME(0x4E, 0x80, 0x10);
            ENEMY_NAME(0x4F, 0x80, 0x20);
            ENEMY_NAME(0x4D, 0x80, 0x30);
            ENEMY_NAME(0x51, 0x80, 0x40);
            ENEMY_NAME(0x53, 0x80, 0x50);
            ENEMY_NAME(0x52, 0x80, 0x60);
            ENEMY_NAME(0x56, 0x80, 0x70);
            ENEMY_NAME(0x58, 0x80, 0x80);
            ENEMY_NAME(0x59, 0x80, 0x90);
            ENEMY_NAME(0x57, 0x80, 0xA0);
            ENEMY_NAME(0x5B, 0x80, 0xB0);
            ENEMY_NAME(0x5D, 0x80, 0xC0);
            ENEMY_NAME(0x5C, 0x80, 0xD0);
            ENEMY_NAME(0x60, 0x80, 0xE0);
            ENEMY_NAME(0x62, 0x00, 0x00);
            ENEMY_NAME(0x61, 0x00, 0x10);
            ENEMY_NAME(0x65, 0x00, 0x20);
            ENEMY_NAME(0x67, 0x00, 0x30);
            ENEMY_NAME(0x66, 0x00, 0x40);
            ENEMY_NAME(0x6A, 0x00, 0x50);
            ENEMY_NAME(0x6C, 0x00, 0x60);
            ENEMY_NAME(0x6F, 0x00, 0x70);
            ENEMY_NAME(0x79, 0x00, 0x80);
            ENEMY_NAME(0x7E, 0x00, 0x90);
            ENEMY_NAME(0x8E, 0x80, 0xC0);
            ENEMY_NAME(0x8F, 0x00, 0xA0);
            ENEMY_NAME(0x91, 0x00, 0xB0);
            ENEMY_NAME(0x90, 0x00, 0xC0);
            ENEMY_NAME(0x92, 0x00, 0xD0);
            ENEMY_NAME(0x85, 0x00, 0xE0);
            ENEMY_NAME(0x86, 0x00, 0xF0);
            ENEMY_NAME(0x84, 0x80, 0x00);
            ENEMY_NAME(0x88, 0x80, 0x10);
            ENEMY_NAME(0x80, 0x80, 0x20);
            ENEMY_NAME(0x81, 0x80, 0x30);
            ENEMY_NAME(0x7F, 0x80, 0x40);
            ENEMY_NAME(0x83, 0x80, 0x50);
            ENEMY_NAME(0x8A, 0x80, 0x60);
            ENEMY_NAME(0x89, 0x80, 0x70);
            ENEMY_NAME(0x8D, 0x80, 0x80);
            ENEMY_NAME(0x94, 0x80, 0x90);
            ENEMY_NAME(0x97, 0x80, 0xA0);
            ENEMY_NAME(0x74, 0x80, 0xB0);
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
            NAME_AT(CHARA_ARCHER, 0x0, 0x10)
            NAME_AT(CHARA_CASTER, 0x0, 0x20)
            NAME_AT(CHARA_GILGAMESH, 0x0, 0x60)
            NAME_AT(CHARA_ELIZABETH_PARTNER, 0x0, 0x70)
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
            NAME_AT(CHARA_ELIZABETH_2, 0x50, 0x40)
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
            NAME_AT(CHARA_ROBIN, 0xA0, 0x20)
            NAME_AT(0x19, 0x50, 0x10)
            NAME_AT(CHARA_ARCHER_3, 0x50, 0x20)
            NAME_AT(CHARA_CASTER_3, 0x50, 0x50)
        case 0x2A:
        case CHARA_ARCHER_2:
        case CHARA_CASTER_2:
        case CHARA_GILGAMESH_2:
            u = 0x50;
            v = 0x70;
            break;
            NAME_AT(CHARA_GAWAIN_2, 0xA0, 0x30)
        }
    }
    {
        float fw = w, py = pos.y, fu = u, fv = v;
        BattleHud_DrawImageRect((color.a << 24) | 0xFFFFFF, tex, 0, 0, pri, pos.x, py, fw, 16.0f, fu, fv);
    }
}

#undef NAME_AT

#undef NAME_AT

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
                    Play(0x22, true);
                    hud->resultTimer = 0;
                    hud->supportFlags |= HUD_TURN_LIMIT_SOUND_PLAYED;
                } else
                    hud->resultTimer++;
            }
            Layout_Update(&hud->turnLimitLayout);
            int turn = battle->turn;
            float step;
            if (turn == 0)
                step = 0.05f;
            else if (turn == 1)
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
        Layout_Update(&hud->cmdLayout);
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
#ifdef CCC_PORT
    WidePlace display(LABEL_DISPLAY);
#endif
    Battle *battle = Battle_Get();
    if (battle && !battle->active)
        return;
    if (hud->turnCountVisible) {
        if (battle->turnLimit > 0) {
            int shown = battle->turnLimit - battle->turn;
            if (shown >= 10)
                shown = 9;
            else if (shown < 0)
                shown = 0;
            Layout_ShowPartNamed(&hud->cmdLayout, s_act_no_00, true);
            Layout_SetPartNamed(&hud->cmdLayout, s_act_no_00, g_BattleHudDigitImages[shown]);
            Layout_ShowPartNamed(&hud->cmdLayout, s_turn_no_00, false);
            Layout_ShowPartNamed(&hud->cmdLayout, s_turn_no_01, false);
            Layout_SetPartNamed(&hud->cmdLayout, s_turn_name, 0x1F400C0);
        } else {
            Layout_ShowPartNamed(&hud->cmdLayout, s_act_no_00, false);
            Layout_ShowPartNamed(&hud->cmdLayout, s_turn_no_00, true);
            Layout_ShowPartNamed(&hud->cmdLayout, s_turn_no_01, true);
            int shown = battle->turn + 1;
            if (shown >= 100)
                shown = 99;
            int tens = shown / 10;
            shown = shown % 10;
            Layout_SetPartNamed(&hud->cmdLayout, s_turn_no_01, g_BattleHudDigitImages[tens]);
            Layout_SetPartNamed(&hud->cmdLayout, s_turn_no_00, g_BattleHudDigitImages[shown]);
            Layout_SetPartNamed(&hud->cmdLayout, s_turn_name, 0x1F400BF);
        }
    } else {
        Layout_ShowPartNamed(&hud->cmdLayout, s_act_no_00, true);
        Layout_ShowPartNamed(&hud->cmdLayout, s_turn_no_00, false);
        Layout_ShowPartNamed(&hud->cmdLayout, s_turn_no_01, false);
        Layout_SetPartNamed(&hud->cmdLayout, s_turn_name, 0x1F400BE);
    }
    int visible = 1;
    if (hud->cmdPanelKind == -1)
        visible = 0;
    else {
        if (Battle_ShowsTurnLimit() && hud->cmdPanelFlags == 0)
            Layout_Draw(&hud->turnLimitLayout);
#ifdef CCC_PORT
        WidePlace sides(LABEL_SIDES);
#endif
        BattleHud_DrawCmdPanel(hud);
        BattleHud_DrawLog(hud);
    }
    if (hud->resultVisible)
        BattleHud_DrawResult(hud);
    else {
        if (hud->logFadeState != -1) {
            int alpha = 255;
            if (hud->logFadeState == 0) {
                alpha = ((hud->logFadeFrame - 1) * hud->logFadeFrame / 2) * 255 / 15;
            }
            unsigned int color = (alpha << 24) | 0xFFFFFF;
            Pos2 spritePos(145.0f, 256.0f);
            Pos2 unused;
            BattleHud_DrawSprite(spritePos.x, spritePos.y, 1.0f, 1.0f, 0.0f, color, 0, 0, 0x1F400A4, 0, 12, true, true);
            BattleHud_HideLogParts(hud);
            Layout_SetFlags(&hud->helpLayout, g_LayoutHidden);
        }
        {
#ifdef CCC_PORT
            WidePlace sides(LABEL_SIDES);
#endif
            if (visible)
                BattleHud_DrawUnitPanels(hud);
            if (hud->cmdPanelVisible)
                Layout_Draw(&hud->cmdLayout);
        }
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
            Rect rect;
            rect.x = 0.0f;
            rect.y = 240.0f;
            rect.w = 480.0f;
            rect.h = 272.0f;
            FadeRect_SetRect(hud->messageFade, &rect);
            FadeRect_Draw((FadeRect *)hud->messageFade);
            Pos2 pos(240.0f, (rect.y + rect.h) * 0.5f);
            const char *text = hud->message;
            int width = Text_Measure(text, (int)g_LayoutTextScale.x, -1);
            pos.x -= (float)(width >> 1);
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
    BattleUnit *player = At(battle->units, 0);
    Actor *actor;
    if (player && (actor = player->actor))
        id = actor->id;
    CharaId_GetVsImage(id, ids);
    if (ids[0] != -1)
        Layout_SetPartNamed(&hud->vsLayout, s_name_00, ids[0]);
    BattleUnit *foeMaster = At(battle->units, 3);
    int masterId = -1, masterCharaId = -1;

    if (foeMaster && foeMaster->actor) {
        masterId = foeMaster->actor->id;
        masterCharaId = foeMaster->actor->charaId;
    }
    BattleUnit *foe = At(battle->units, 1);
    int foeId = -1, foeCharaId = -1;
    if (foe && foe->actor) {
        foeId = foe->actor->id;
        foeCharaId = foe->actor->charaId;
    }
    int nameImage = -1, houguImage = -1, tarotImage = -1;
    const char *namePart = 0;
    BattleHud_GetHouguImages(
        masterId, foeId, masterCharaId, foeCharaId, &nameImage, &houguImage, &tarotImage, &namePart);
    if (ids[0] != -1) {
        const char *name = namePart ? namePart : s_name_01;
        Layout_SetPartNamed(&hud->vsLayout, s_name_02, nameImage);
        Layout_SetPartNamed(&hud->vsLayout, name, houguImage);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_00, tarotImage);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_01, tarotImage);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_02, tarotImage);
        if (namePart)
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
        BattleSideCopy side = Battle_GetSide(0);
        int id = side.cmd[turn];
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
            if (Layout_IsMotionStop(&hud->cmdLayout)) {
                if (hud->cmdPanelFlags & HUD_CMD_PANEL_MOTION_REQUESTED) {
                    hud->cmdPanelFlags &= ~HUD_CMD_PANEL_MOTION_REQUESTED;
                    hud->cmdPanelFlags |= HUD_CMD_PANEL_MOTION_PLAYS;
                    int motion = -1;
                    switch (hud->cmdPanelRequest - 1) {
                    case 1:
                        motion = 0x12;
                        break;
                    case 2:
                        motion = 0x13;
                        break;
                    case 3:
                        motion = 0x14;
                        break;
                    }
                    if (motion >= 0) {
                        Layout_PlayMotion(&hud->l3C0, motion, 1, 0);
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
                    bool playsSound = false;
                    if (hud->revealIndex < 0) {
                        hud->revealIndex = 0;
                        playsSound = true;
                    }
                    for (int i = 0; i < hud->foeCmdCount; i++) {
                        bool revealed = hud->revealIndex >= i;
                        if (!revealed && hud->revealFrames[i - 1] >= 3) {
                            if (hud->revealFrames[i - 1] == 3) {
                                hud->revealIndex++;
                                playsSound = true;
                            }
                            revealed = true;
                        }
                        if (revealed) {
                            if (++hud->revealFrames[i] > 16) {
                                hud->revealFrames[i] = 17;
                                if (i == hud->foeCmdCount - 1)
                                    hud->revealing = false;
                            }
                        }
                    }
                    if (playsSound)
                        Play(0xC, false);
                }
            }
        }
    }
}

void BattleHud_DrawLog(BattleHud *hud)
{
    float angle = 0.0f;
    Vec2A scale;
    LayoutColor textColorPart;
    LayoutColor partColor, iconColor;
    if (hud->logId != -1) {
        int texture = -1;
        if (hud->logLevel >= 7)
            texture = 0x1F400C3;
        else if (hud->logLevel > 0)
            texture = hud->logLevel + 0x1F4003D;
        int alpha = g_BattleLogAlpha[hud->logFrame];
        float size = g_BattleLogScale[hud->logFrame];
        Addr part = Layout_FindPart(&hud->cmdLayout, s_act_no_00);
        if (texture != -1) {
            textColorPart = Layout_GetPartColor(&hud->cmdLayout, part);
            textColorPart.a = alpha;
            scale.x = size;
            scale.y = size;
            Layout_SetPartScale(&hud->cmdLayout, part, &scale);
            Layout_SetPartColor(&hud->cmdLayout, part, textColorPart);
            Layout_SetPart(&hud->cmdLayout, part, texture);
        } else
            Layout_SetPart(&hud->cmdLayout, part, 0x1F4003E);
    }
    for (int i = 0; i < 2; i++) {
        Battle_IsAutoBattle();
        int id = hud->logTurns[i].id;
        if (id != -1) {
            int iconImage = 0, textImage = 0;
            if (id == 0) {
                iconImage = 0x1F40012;
                textImage = 0x1F40036;
            } else if (id == 1) {
                iconImage = 0x1F40013;
                textImage = 0x1F40037;
            } else if (id == 2) {
                iconImage = 0x1F40014;
                textImage = 0x1F40038;
            } else if (id == 3) {
                iconImage = 0x1F40011;
                textImage = 0x1F40039;
            } else if (id == 4) {
                iconImage = 0x1F40005;
                textImage = 0x1F4003A;
            }
            Vec2A textPos, iconPos;
            textPos.x = 0.0f;
            textPos.y = 0.0f;
            iconPos.x = 0.0f;
            iconPos.y = 0.0f;
            Addr textPart, iconPart, textColorPart, iconColorPart;
            bool on = true;
            if (i == 0) {
                textPart = Layout_FindPart(&hud->helpLayout, s_bst_font_pc);
                iconPart = Layout_FindPart(&hud->helpLayout, s_bst_icon_pc);
                textColorPart = Layout_FindPart(&hud->helpLayout, s_cmd_pc_01);
                iconColorPart = Layout_FindPart(&hud->helpLayout, s_cmd_pc_01);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_00, false);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_01, false);
            } else {
                textPart = Layout_FindPart(&hud->helpLayout, s_bst_font_enm);
                iconPart = Layout_FindPart(&hud->helpLayout, s_bst_icon_enm);
                textColorPart = Layout_FindPart(&hud->helpLayout, s_cmd_enm_01);
                iconColorPart = Layout_FindPart(&hud->helpLayout, s_cmd_enm_01);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_00, false);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_01, false);
                on = false;
            }
            Layout_GetPartPos(&hud->helpLayout, textPart, (Vec2 *)&textPos);
            Layout_GetPartPos(&hud->helpLayout, iconPart, (Vec2 *)&iconPos);
            partColor = Layout_GetPartColor(&hud->helpLayout, textColorPart);
            iconColor = Layout_GetPartColor(&hud->helpLayout, iconColorPart);
            BattleHud_DrawSprite(
                iconPos.x, iconPos.y, 1.0f, 1.0f, angle, iconColor.word, 0, 0, iconImage, 0, 12, 1, true);
            BattleHud_DrawSprite(
                textPos.x, textPos.y, 1.0f, 1.0f, angle, partColor.word, 0, 0, textImage, 0, 12, on, true);
        }
    }
}

inline bool HasAnyEffect(BattleUnit *unit)
{
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 3; j++)
            if (unit->effects[i].flags[j])
                return true;
    return false;
}

inline bool Get(const EffectGroup *group, int word, int bit)
{
    return (group->flags[word] & (1 << bit)) != 0;
}

inline bool HasEffect(const BattleUnit *unit, int group, int flag)
{
    int word, bit;
    Flag_Split(flag, &word, &bit);
    return Get(&unit->effects[group], word, bit);
}

static inline int FindAilmentIcon(BattleUnit *unit, int tex)
{
    if (unit->HasAilment(1))
        tex = 0x1F4000D;
    else if (unit->HasAilment(2))
        tex = 0x1F4000E;
    else if (unit->HasAilment(AILMENT_POISON))
        tex = 0x1F40004;
    else if (unit->HasAilment(AILMENT_PARALYSIS))
        tex = 0x1F40005;
    else if (unit->HasAilment(0x20))
        tex = 0x1F400CF;
    return tex;
}

void BattleHud_DrawStatusIcons(BattleHud *hud, int who)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    BattleUnit *unit = battle->GetUnit(who);
    Pos3 pos;
    LayoutColor color;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int x, y, k;
    if (who == 0) {
        Layout_ReadPartPos3(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_bst_icon_00), (Vec4 *)&pos);
        color = Layout_GetPartColorNamed(&hud->cmdLayout, s_bst_icon_00);
        float fx = pos.x, fy = pos.y;
        k = hud->supportFlags & HUD_SUPPORT_OPEN;
        x = (int)fx;
        y = (int)fy;
    } else {
        Layout_ReadPartPos3(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_bst_icon_01), (Vec4 *)&pos);
        color = Layout_GetPartColorNamed(&hud->cmdLayout, s_bst_icon_01);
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
        tex = FindAilmentIcon(unit, tex);
        if (tex != -1) {
            BattleHud_DrawSprite(
                (float)x, (float)y, 1.0f, 1.0f, 0.0f, (color.a << 24) | 0xFFFFFF, 0, 0, tex, 0, pri, true, true);
            cx += step;
        }
    }
    if (unit->statusMask) {
        BattleHud_DrawSprite(
            (float)cx, (float)y, 1.0f, 1.0f, 0.0f, (color.a << 24) | 0xFFFFFF, 0, 0, 0x1F40011, 0, pri, true, true);
        cx += step;
    }
    if (HasAnyEffect(unit)) {
        for (int i = 0; i < 7; i++) {
            for (unsigned int j = 0; j < 20; j++) {
                int tex = -1;
                if (HasEffect(unit, i, g_StatusIconEffects[j])) {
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
                        BattleHud_DrawSprite((float)cx, (float)y, 1.0f, 1.0f, 0.0f, (color.a << 24) | 0xFFFFFF, 0, 0,
                            tex, 0, pri, true, true);
                        cx += step;
                    }
                    if (tex == 0x1F40001 || tex == 0x1F40002 || tex == 0x1F40003)
                        break;
                }
            }
        }
    }
}

void BattleHud_DrawSkillList(BattleHud *hud)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    BattleUnit *units = (BattleUnit *)battle->units;
    BattleUnit *master = units->master;
    if (!master)
        return;
    Vec3A listPos;
    LayoutColor partColor;
    listPos.x = 0.0f;
    listPos.y = 0.0f;
    listPos.z = 0.0f;
    Layout_ReadPartPosColor(&hud->supportLayout, 4, (Vec4 *)&listPos, (LayoutColor *)&partColor);
    Pos2 framePos(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_mp), (Vec2 *)&framePos);
    Pos2 costPos(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_no_00), (Vec2 *)&costPos);
    Pos2 iconPos(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_icon), (Vec2 *)&iconPos);
    Pos2 namePos(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_font), (Vec2 *)&namePos);
    int top = hud->supportKind[hud->supportCursor] - hud->supportKind[hud->supportRow];
    int none = 1;
    for (int i = 0; i < 6; i++) {
        unsigned int color = (partColor.a << 24) | 0xF0F0F0;
        int index = top;
        index += i;
        Addr equipSkill = Master_GetEquipSkill(master->actor, (int)((unsigned int)top + i), 0);
        if (equipSkill != -1) {
            if (hud->supportKind[hud->supportRow] == i)
                color = (partColor.a << 24) | 0x48300D;
            if (!Skill_TryPayMp(equipSkill, master->actor, 0))
                color = (partColor.a << 24) | 0x969696;
            if (Skill_IsBlocked(equipSkill))
                color = (partColor.a << 24) | 0x969696;
            BattleHud_DrawSprite(
                framePos.x, framePos.y + (float)(i * 21), 1.0f, 1.0f, 0.0f, color, 0, 0, 0x1090020, 0, 15, true, true);
            BattleHud_DrawSkillRow((int)iconPos.x, (int)iconPos.y, (int)namePos.x, (int)namePos.y, (int)costPos.x,
                (int)costPos.y, equipSkill, color, i, master->actor, hud->supportKind[hud->supportRow] == i,
                partColor.word);
            none = 0;
        }
    }
    if (none) {
        g_BattleHelpVisible = 1;
        g_BattleHelpMode = 0;
        g_BattleHelpMode |= 0x10;
    }
    Layout_ReadPartPosColor(&hud->supportLayout, 0, (Vec4 *)&listPos, (LayoutColor *)&partColor);
    Actor *actor = master->actor;
    int mp = Chara_GetMp(actor);
    int maxMp = Chara_GetMaxMp(actor);
    int percent = 0;
    if (maxMp > 0)
        percent = (int)((float)mp / (float)maxMp * 100.0f);
    Pos2 gaugePos(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_master_2), (Vec2 *)&gaugePos);
    BattleHud_DrawSprite(
        gaugePos.x, gaugePos.y, 1.0f, 1.0f, 0.0f, (partColor.a << 24) | 0xFFFFFF, 0, 0, 0x1F40074, 0, 14, true, true);
    Pos2 mpPos(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_mst_mp), (Vec2 *)&mpPos);
    partColor = Layout_GetPartColorNamed(&hud->supportLayout, s_mst_mp);
    BattleHud_DrawNumber4(mp, (int)mpPos.x, (int)mpPos.y, partColor, 14, 0x1340016, 12);
    Pos2 barPos(0.0f, 0.0f);
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_mst_mpgage), (Vec2 *)&barPos);
    int barX = (int)barPos.x, barY = (int)barPos.y;
    float shownPercent = (float)percent;
    BattleHud_DrawPercentBar(barX, barY, (partColor.a << 24) | 0xFFFFFF, 0x1F40028, 0, 0, 14, 0, shownPercent, 0.0f);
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

int BattleHud_DrawSprite(float x, float y, float scaleX, float scaleY, float angle, unsigned color, int srcX, int srcY,
    int id, int layer, int priority, unsigned char right, unsigned char down)
{
    TexRef *sprite = TexBank_GetImage(id);
    if (!sprite)
        return 0;
    int dx, dy;
    dx = right ? sprite->halfWidth : (int)(0u - sprite->halfWidth);
    dy = down ? sprite->halfHeight : (int)(0u - sprite->halfHeight);
    return Gfx_DrawSprite((int)(x + dx), (int)(y + dy), scaleX, scaleY, angle, color, srcX, srcY, id, layer, priority);
}

BattleHud *BattleHud_Init(BattleHud *hud)

{
    Layout_Init(&hud->cmdLayout);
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
            BattleHud_ProjectBone((Addr)hud, unit, marker.x, marker.y, marker.z, (Vec3W *)position);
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
        case 0: {
            Pos2W a(135.0f, 256.0f);
            *(Pos2W *)&hud->damageSurfaces[i] = a;
            break;
        }
        case 1: {
            Pos2W b(290.0f, 256.0f);
            *(Pos2W *)&hud->damageSurfaces[i] = b;
            break;
        }
        }
    }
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
                hud->recoveryMarkers[i].next = Clamp<int>(hud->recoveryMarkers[i].next, 0, 99999);
                Layout_PlayMotion(&hud->recoveryLayouts[i], 4, 1, 0);
                BattleHud_SetNumber(&hud->recoveryLayouts[i], hud->recoveryMarkers[i].next, 0x1090016);
                hud->recoveryMarkers[i].next = -1;
            }
        }
        Layout_Update(&hud->recoveryLayouts[i]);
    }
}

inline unsigned int PackColor(LayoutColor *layoutColor)
{
    unsigned int value = layoutColor->rgba[1] << 8 | layoutColor->rgba[0];
    value |= layoutColor->rgba[3] << 24;
    value |= layoutColor->rgba[2] << 16;
    return value;
}

void BattleHud_DrawResultRow(BattleHud *hud, int *values, int kind)
{
    Pos3 pos(0.0f, 0.0f, 0.0f);
    LayoutColor partColor;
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
        Layout_ReadPartPos3(&hud->resultLayout, part[i], (Vec4 *)&pos);
        partColor = Layout_GetPartColor(&hud->resultLayout, part[i]);
        BattleHud_DrawFiveDigits(values[i], (int)pos.x, (int)pos.y, PackColor(&partColor), 0);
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
        Gfx_DrawPoly(quad, 0.0f, 0.0f, mode, 0, texture, 0, priority);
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
            Gfx_DrawPoly(quad, 0.0f, 0.0f, mode, 0, texture, 0, priority);
        }
    }
}

struct HelpSurface {
    Pos2 pos;
    char p[0x10];
    LayoutColor col;
    char q[0x20];

    void Set(LayoutColor k) { col.word = k.word; }

    VTABLE
    VIRTUAL_DTOR(HelpSurface);
    VIRTUAL(2, void, Draw, (), (void *), (self));
};

struct Hud {
    char p[0x60];
    char l60[0x420];
    char l480[0x60];
    HelpSurface surf[7];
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

static inline void DrawHelpTexts(Hud *hud, Layout *l480, Layout *layout, const char *nm)
{
    if (hud->msg.frame >= 0 && hud->msg.kind != 2) {
        Addr part = Layout_FindPart(l480, (const char *)(Addr)(hud->msg.side == 0 ? s_skl_font_pc : s_skl_font_enm));
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(l480, part, (Vec2 *)&pos);
        if (hud->msg.side == 1) {
            int tw = Text_Measure(g_BattleHelpText, 15, -1);
            pos.x -= (float)tw;
            pos.x += 15.0f;
        }
        LayoutColor color = Layout_GetPartColor(l480, part);
        Text_DrawFormatted(pos.x, pos.y, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, g_BattleHelpText, 16, color.word, 0,
            0x200000, 0, 14, 0, 0);
    }
    Layout_ShowPartNamed(layout, nm, false);
    if (g_BattleHelpMode & 2) {
        Addr part = Layout_FindPart(layout, s_help_font);
        LayoutColor color = Layout_GetPartColor(layout, part);
        int cv = color.word;
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(layout, part, (Vec2 *)&pos);
        pos.y += 8.0f;
        Text_DrawFormatted(
            pos.x, pos.y, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, g_BattleHelpText, 16, cv, 0, 0x200000, 0, 14, 0, 0);
        Layout_ShowPartNamed(layout, nm, true);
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
    LayoutColor partColor = Layout_GetPartColorNamed(l480, s_dmg_no);
    Pos3 at(240.0f, 248.0f, 0.0f);
    Layout *l60;
    const char *nm;
    bool battleHelpVisible = g_BattleHelpVisible;
    l60 = (Layout *)hud->l60;
    nm = s_help_icon;
    if (g_BattleHelpVisible && !(g_BattleHelpMode & 2) && (g_BattleHelpMode & 8)) {
        int n = Digits(*(HelpNumber *)&g_BattleHelpValue);
        TexBank_GetImage(g_BattleHelpImage);
        float w = 19.0f;
        Pos2 p(at.x - (float)n * w * 0.5f, at.y);
        int d[5];
        bool battleHelpVisible[5];
        for (int i = 0; i < 5; i++) {
            d[i] = 0;
            battleHelpVisible[i] = false;
        }
        int stage = BattleHud_GetHelpKind();
        if (stage == 0 || stage == 6)
            partColor.a = 255;
        Digits_Split5(g_BattleHelpValue, d);
        for (int i = 0; 5 > i; i++) {
            if (i == 0) {
                if (d[i] <= 0)
                    continue;
                battleHelpVisible[i] = true;
            } else if (i == 4)
                battleHelpVisible[i] = true;
            else {
                if (!battleHelpVisible[i - 1] && d[i] <= 0)
                    continue;
                battleHelpVisible[i] = true;
            }
            BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, partColor.word, 0, 0, d[i] + 0x1090002, 0, 14, true, true);
            p.x += w;
        }
        if (g_BattleHelpSide == 0) {
            LayoutColor color = Layout_GetPartColorNamed(l480, s_damage_pc);
            partColor.r = color.r;
            partColor.g = color.g;
            partColor.b = color.b;
            if (stage == 0 || stage == 6)
                partColor.a = 255;
        } else if (g_BattleHelpSide == 1) {
            LayoutColor color = Layout_GetPartColorNamed(l480, s_damage_enm);
            partColor.r = color.r;
            partColor.g = color.g;
            partColor.b = color.b;
            if (stage == 0 || stage == 6)
                partColor.a = 255;
        }
        int z = g_BattleHelpSide;
        HelpSurface *surface = &hud->surf[z];
        surface->col.word = partColor.word;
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
        HudHelp_Clear(&hud->msg);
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
    FileBuf_Load((FileRef *)hud->text, (Addr)s_battle_interface_btl_msg_bin);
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
        Surface *surface = &hud->damageSurfaces[xi];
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
        g_BattleHudCmdParts[xi] =
            Layout_FindPartIndex(&hud->cmdLayout, (const char *)AS_POINTER(g_BattleHudCmdPartNames[xi]));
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
        hud->logSlots[xi].state = HUD_CHAIN_HIDDEN;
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
    const Pos2 *pos = self;
    return pos->x;
}

inline int WaveValue(const Pos2 *wave, int rises, float low, float high)
{
    int result;
    if (rises)
        result = (int)(Get(wave) * (high - low) + low);
    else
        result = (int)(Get(wave) * (low - high) + high);
    return result;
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

inline const ActionSource &SupportOf(const Battle *battle, int side)
{
    return *(const ActionSource *)((const char *)battle + 0x200 + side * 0x10C);
}

struct MsgTable {
    int a[5];
};

struct MsgTail {
    int a[3];
    int v[2];
};

inline int CmdOf(const BattleSide *side, int index, int slot)
{
    return side[index].cmd[slot];
}

inline unsigned char IsCmdUsed(const BattleSide *side, int index, int slot)
{
    return side[index].used[slot];
}

inline unsigned char IsCmdParalyzed(const BattleSide *side, int index, int slot)
{
    return side[index].paralyzed[slot];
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
        Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdIconParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdIconParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdParts[i], -1);
    int idx = hud->lastActionIdx;
    if (idx < 0)
        idx = 0;
    else if (idx >= sizeof(g_CmdPanelCountImages) / sizeof(g_CmdPanelCountImages[0]))
        idx = 5;
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_no_03_00, g_CmdPanelCountImages[idx]);
    Layout_ReadPartPosColor(&hud->cmdLayout, g_BattleHudCmdParts[4], (Vec4 *)&pos, &col);
    if (unit && unit->HasStatus(3))
        BattleHud_DrawSprite(pos.x - 109.0f, pos.y + 55.0f, 1.0f, 1.0f, 0.0f, col.a << 24 | 0xFFFFFF, 0x100, 0,
            0x1F400AB, 0, 12, true, true);
}

static inline void ColorEnemyCmd(BattleHud *hud, int n, int res, LayoutColor &color)
{
    color = Layout_GetPartColorNamed(&hud->cmdLayout, g_EnemyCmdBgParts[n]);
    if (res == 0)
        color = BattleHud_GetCmdColor(hud, 2, color.a);
    else if (res == 1)
        color = BattleHud_GetCmdColor(hud, 1, color.a);
    else if (res == 2)
        color = BattleHud_GetCmdColor(hud, 3, color.a);
    else
        color = BattleHud_GetCmdColor(hud, 4, color.a);
    Layout_SetPartColorNamed(&hud->cmdLayout, g_EnemyCmdBgParts[n], color);
}

static inline void ColorPlayerCmd(BattleHud *hud, int n, int res, LayoutColor &color)
{
    color = Layout_GetPartColorNamed(&hud->cmdLayout, g_PlayerCmdBgParts[n]);
    if (res == 0)
        color = BattleHud_GetCmdColor(hud, 1, color.a);
    else if (res == 1)
        color = BattleHud_GetCmdColor(hud, 2, color.a);
    else if (res == 2)
        color = BattleHud_GetCmdColor(hud, 3, color.a);
    else
        color = BattleHud_GetCmdColor(hud, 4, color.a);
    Layout_SetPartColorNamed(&hud->cmdLayout, g_PlayerCmdBgParts[n], color);
}

static inline void MarkEnemyCmd(BattleHud *hud, int slot, int color, int icon, int name, LayoutColor &partColor)
{
    partColor = Layout_GetPartColorNamed(&hud->cmdLayout, g_EnemyCmdBgParts[slot]);
    partColor = BattleHud_GetCmdColor(hud, color, partColor.a);
    Layout_SetPartColorNamed(&hud->cmdLayout, g_EnemyCmdBgParts[slot], partColor);
    Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdIconParts[slot], icon);
    Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdParts[slot], name);
}

static inline void MarkPlayerCmd(BattleHud *hud, int slot, int color, int icon, int name, LayoutColor &partColor)
{
    partColor = Layout_GetPartColorNamed(&hud->cmdLayout, g_PlayerCmdBgParts[slot]);
    partColor = BattleHud_GetCmdColor(hud, color, partColor.a);
    Layout_SetPartColorNamed(&hud->cmdLayout, g_PlayerCmdBgParts[slot], partColor);
    Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdIconParts[slot], icon);
    Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdParts[slot], name);
}

static inline void DrawMatchupSign(
    BattleHud *hud, int slot, int texture, LayoutColor &color, Pos3 &pos, LayoutColor &signColor)
{
    pos.x = 0.0f;
    pos.y = 0.0f;
    Layout_ReadPartPos(&hud->cmdLayout, s_btl_sign_00, pos);
    pos.y += slot * 32.0f;
    signColor = Layout_GetPartColorNamed(&hud->cmdLayout, s_btl_sign_00);
    color.a = signColor.a;
    if (g_CmdPanelPriority == 0)
        g_CmdPanelPriority = Layout_GetPartPriorityNamed(&hud->cmdLayout, s_btl_sign_00);
    BattleHud_DrawSprite(pos.x, pos.y, 1.0f, 1.0f, 0.0f, color.word, 0, 0, texture, 0, g_CmdPanelPriority, true, true);
}

static inline void ReadPlayerSupportMark(
    BattleHud *hud, int slot, Pos3 &iconPos, LayoutColor &iconColor, Pos3 &framePos, LayoutColor &frameColor)
{
    iconPos.x = 0.0f;
    iconPos.y = 0.0f;
    Layout_ReadPartPos(&hud->cmdLayout, s_cdc_icon_pc, iconPos);
    iconPos.y += slot * 32.0f;
    iconColor = Layout_GetPartColorNamed(&hud->cmdLayout, s_cdc_icon_pc);
    framePos.x = 0.0f;
    framePos.y = 0.0f;
    Layout_GetPartPos(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_cdc_bg_pc), (Vec2 *)&framePos);
    framePos.y += slot * 32.0f;
    frameColor = Layout_GetPartColorNamed(&hud->cmdLayout, s_cdc_bg_pc);
}

static inline bool DrawAttackButton(BattleHud *hud, BattleUnit *unit, Pos3 &p, LayoutColor &color)
{
    bool fl;
    fl = unit->HasStatus(1);
    Layout_ShowPartNamed(&hud->cmdLayout, s_seal_01_01, fl);
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_ReadPartPos(&hud->cmdLayout, g_CmdPanelIcon00Part, p);
    color = Layout_GetPartColorNamed(&hud->cmdLayout, g_CmdPanelIcon00Part);
    BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, color.word, 0, 0, 0x1F4002E, 0, 12, true, true);
    return fl;
}

static inline bool DrawBreakButton(BattleHud *hud, BattleUnit *unit, Pos3 &p, LayoutColor &color)
{
    bool fl;
    fl = unit->HasStatus(0);
    Layout_ShowPartNamed(&hud->cmdLayout, s_seal_01_02, fl);
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_ReadPartPos(&hud->cmdLayout, g_CmdPanelIcon02Part, p);
    color = Layout_GetPartColorNamed(&hud->cmdLayout, g_CmdPanelIcon02Part);
    BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, color.word, 0, 0, 0x1F40030, 0, 12, true, true);
    return fl;
}

static inline bool DrawGuardButton(BattleHud *hud, BattleUnit *unit, Pos3 &p, LayoutColor &color)
{
    bool fl;
    fl = unit->HasStatus(2);
    Layout_ShowPartNamed(&hud->cmdLayout, s_seal_01_00, fl);
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_ReadPartPos(&hud->cmdLayout, g_CmdPanelIcon01Part, p);
    color = Layout_GetPartColorNamed(&hud->cmdLayout, g_CmdPanelIcon01Part);
    BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, color.word, 0, 0, 0x1F4002F, 0, 12, true, true);
    return fl;
}

extern void BattleHud_DrawCmdPanel(BattleHud *hud)
{
    Pos3 pos;
    LayoutColor col;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Layout_ReadPartPosColor(
        &hud->cmdLayout, ((const MsgTail *)((MsgTable *)g_BattleHudCmdParts))->v[0], (Vec4 *)&pos, &col);
    Battle *b = Battle_Get();
    if (!b)
        return;
    BattleUnit *unit = Battle_GetPlayerUnit(0);
    if (!unit)
        return;
    bool tg = unit->HasStatus(3);
    Layout_ShowPartNamed(&hud->cmdLayout, s_seal_02, tg);
    BattleSide *side = b->side;
    Pos3 base;
    Pos3 *bp = &base;
    base.x = 0.0f;
    base.y = 0.0f;
    for (int i = 0; i < 3; i++) {
        bool on = false, fl = false;
        if (i == 0) {
            on = side[0].pickedCmd == BATTLE_CMD_ATTACK;
            if (unit) {
                Pos3 p;
                LayoutColor c;
                fl = DrawAttackButton(hud, unit, p, c);
                if (on) {
                    Layout_SetPartNamed(&hud->cmdLayout, s_btl_slt_08, 0x1F4006D);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x - 32.0f;
                    base.y = q.y + 14.0f;
                }
            }
        } else if (i == 1) {
            on = side[0].pickedCmd == BATTLE_CMD_BREAK;
            if (unit) {
                Pos3 p;
                LayoutColor c;
                fl = DrawBreakButton(hud, unit, p, c);
                if (on) {
                    Layout_SetPartNamed(&hud->cmdLayout, s_btl_slt_08, 0x1F4006F);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x - 1.0f;
                    base.y = q.y - 31.0f;
                }
            }
        } else if (i == 2) {
            on = side[0].pickedCmd == BATTLE_CMD_GUARD;
            if (unit) {
                Pos3 p;
                LayoutColor c;
                fl = DrawGuardButton(hud, unit, p, c);
                if (on) {
                    Layout_SetPartNamed(&hud->cmdLayout, s_btl_slt_08, 0x1F4006E);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x + 29.0f;
                    base.y = q.y + 14.0f;
                }
            }
        }
        if (on) {
            int al = WaveValue(&(*(Pos2 *)&hud->blinkTimer[1]), hud->blinkOn[1], 0.0f, 255.0f);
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
            hand[k] = CmdOf(sd, k, n);
            hid[k] = k == 1 ? IsCmdUsed(sd, k, n) : 0;
            hit[k] = false;
            miss[k] = false;
            ex = Battle_HasExtraSkillAt(b, n);
            if (sd[k].supportAction == n) {
                q = &b->side[k].support;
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
            Layout_GetPartPos(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_btl_csr_00), (Vec2 *)&p);
            p.y += n * 32.0f;
            LayoutColor c;
            c = Layout_GetPartColorNamed(&hud->cmdLayout, s_btl_csr_00);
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
                LayoutColor c;
                Pos3 q;
                LayoutColor d;
                ReadPlayerSupportMark(hud, n, p, c, q, d);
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
                Layout_GetPartPos(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_cdc_icon_enm), (Vec2 *)&p);
                p.y += n * 32.0f;
                LayoutColor c;
                c = Layout_GetPartColorNamed(&hud->cmdLayout, s_cdc_icon_enm);
                Pos3 q;
                q.x = 0.0f;
                q.y = 0.0f;
                Layout_GetPartPos(&hud->cmdLayout, Layout_FindPart(&hud->cmdLayout, s_cdc_bg_enm), (Vec2 *)&q);
                q.y += n * 32.0f;
                LayoutColor d;
                d = Layout_GetPartColorNamed(&hud->cmdLayout, s_cdc_bg_enm);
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
                    LayoutColor t;
                    DrawMatchupSign(hud, n, tex, c, p, t);
                }
            }
            if (!hid[j] && BattleCmd_IsHougu(hand[j])) {
                if (j == 1) {
                    LayoutColor c;
                    MarkEnemyCmd(hud, n, 7, 0x1F40032, 0x1F40019, c);
                } else if (j == 0) {
                    LayoutColor c;
                    MarkPlayerCmd(hud, n, 7, 0x1F40032, 0x1F40019, c);
                }
            } else if (!hid[j] && BattleCmd_IsSkill(hand[j])) {
                if (j == 1) {
                    LayoutColor c;
                    MarkEnemyCmd(hud, n, 6, 0x1F40032, 0x1F40018, c);
                } else if (j == 0) {
                    LayoutColor c;
                    MarkPlayerCmd(hud, n, 6, 0x1F40032, 0x1F40018, c);
                }
            } else {
                if (j == 1) {
                    LayoutColor c;
                    ColorEnemyCmd(hud, n, res, c);
                    if (hid[1]) {
                        Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdIconParts[n], 0x1F40045);
                        Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdParts[n], 0x1F400BB);
                    } else {
                        switch (hand[j]) {
                        case BATTLE_CMD_NONE:
                            Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdIconParts[n], 0x1F40035);
                            Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdParts[n], 0x1F4001A);
                            break;
                        case BATTLE_CMD_GUARD:
                            Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdIconParts[n], 0x1F4002F);
                            Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdParts[n], 0x1F40016);
                            break;
                        case BATTLE_CMD_ATTACK:
                            Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdIconParts[n], 0x1F4002E);
                            Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdParts[n], 0x1F40015);
                            break;
                        case BATTLE_CMD_BREAK:
                            Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdIconParts[n], 0x1F40030);
                            Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdParts[n], 0x1F40017);
                            break;
                        }
                    }
                } else if (j == 0) {
                    LayoutColor c;
                    ColorPlayerCmd(hud, n, res, c);
                    if (hid[0]) {
                        Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdIconParts[n], 0x1F40045);
                        Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdParts[n], 0x1F400BB);
                    } else {
                        switch (hand[j]) {
                        case BATTLE_CMD_ATTACK:
                            Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdIconParts[n], 0x1F4002E);
                            Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdParts[n], 0x1F40015);
                            break;
                        case BATTLE_CMD_GUARD:
                            Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdIconParts[n], 0x1F4002F);
                            Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdParts[n], 0x1F40016);
                            break;
                        case BATTLE_CMD_BREAK:
                            Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdIconParts[n], 0x1F40030);
                            Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdParts[n], 0x1F40017);
                            break;
                        default:
                            Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdParts[n], 0x1F400BB);
                            break;
                        }
                    }
                }
            }
            if (IsCmdParalyzed(side, j, n) || (u && n < v->stunTurns)) {
                if (j == 1) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed(&hud->cmdLayout, g_EnemyCmdBgParts[n]);
                    c = BattleHud_GetCmdColor(hud, 8, c.a);
                    Layout_SetPartColorNamed(&hud->cmdLayout, g_EnemyCmdBgParts[n], c);
                    Layout_SetPartNamed(&hud->cmdLayout, g_EnemyCmdIconParts[n], mark);
                } else if (j == 0) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed(&hud->cmdLayout, g_PlayerCmdBgParts[n]);
                    c = BattleHud_GetCmdColor(hud, 8, c.a);
                    Layout_SetPartColorNamed(&hud->cmdLayout, g_PlayerCmdBgParts[n], c);
                    Layout_SetPartNamed(&hud->cmdLayout, g_PlayerCmdIconParts[n], mark);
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
        if (hud->logSlots[i].state != HUD_CHAIN_HIDDEN) {
            Layout_ClearFlags(&hud->helpLayout, g_LayoutHidden);
            int id = hud->logSlots[i].chain + 0x1F4005C;
            if (i == 0)
                Layout_SetPartNamed(&hud->helpLayout, s_chain_no_pc, id);
            else if (i == 1)
                Layout_SetPartNamed(&hud->helpLayout, s_chain_no_enm, id);
            Battle_GetActionIdx();
            BattleSideCopy side = Battle_GetSide(0);
            BattleSideCopy b = Battle_GetSide(1);
            if (hud->logSlots[i].state == HUD_CHAIN_SHOW) {
                Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 0);
                hud->logSlots[i].state = HUD_CHAIN_OPENING;
            } else if (hud->logSlots[i].state == HUD_CHAIN_SHOW_NEXT) {
                if (!Layout_IsPlayingMotion(&hud->helpLayout, 0x11))
                    Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 0);
                hud->logSlots[i].state = HUD_CHAIN_OPENING;
            } else if (hud->logSlots[i].state == HUD_CHAIN_CLOSE) {
                if (!Layout_IsPlayingMotion(&hud->helpLayout, 0x11))
                    Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 1);
                hud->logSlots[i].state = HUD_CHAIN_CLOSING;
            } else if (hud->logSlots[i].state == HUD_CHAIN_SHOWN) {
            } else if (hud->logSlots[i].state == HUD_CHAIN_OPENING) {
                if (Layout_IsMotionStop(&hud->helpLayout))
                    hud->logSlots[i].state = HUD_CHAIN_SHOWN;
            } else if (hud->logSlots[i].state == HUD_CHAIN_CLOSING) {
                if (Layout_IsMotionStop(&hud->helpLayout))
                    hud->logSlots[i].state = HUD_CHAIN_HIDDEN;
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

inline void UseSupport(Battle *battle, int kind, int category, int item, Addr skill)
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

inline BattleUnit *RawUnit(REF(BattleUnit) * p, int i)
{
    return p[i];
}

inline int IntAt(int *values, int i)
{
    return values[i];
}

static inline void FindSkillSlotOfRow(BattleHud *hud, int rows, unsigned int &offset, const Addr act)
{
    for (int i = 0; i < rows; offset++) {
        int top = hud->supportCursor[hud->supportKind] - hud->supportRow[hud->supportKind];
        int id = -1;
        if (act)
            id = Chara_GetSkill((Actor *)act, top + offset, 1, 0);
        if (id != -1) {
            if (hud->supportRow[hud->supportKind] == i) {
                hud->supportSkillSlot = top + offset;
                break;
            }
            i += 1;
        }
    }
}

static inline void MoveSupportCursor(BattleHud *hud, const int &old)
{
    BattleHud_UpdateListCursor((void *)AS_POINTER(hud->supportKind), &hud->supportCursor[hud->supportKind],
        &hud->supportRow[hud->supportKind]);
    if (hud->supportKind == 0) {
        int rows = ClampInt(Battle_CountUnitSkills(0), 0, 6);
        unsigned int offset = 0;
        BattleUnit *unit = 0;
        Battle *battle = Battle_Get();
        if (battle)
            unit = RawUnit(battle->units, 0);
        const Addr act = unit ? (Addr)unit->actor : (Addr)0;
        FindSkillSlotOfRow(hud, rows, offset, act);
    }
    int last = BattleHud_CountSupport(hud->supportKind) - 1;
    int cur = hud->supportCursor[hud->supportKind];
    if (cur != old) {
        if (old < cur) {
            if (cur == last)
                ScrollBar_ToEnd(&hud->scrollBar);
            else
                ScrollBar_ScrollDown(&hud->scrollBar, 1);
        } else if (cur == 0)
            ScrollBar_ToTop(&hud->scrollBar);
        else
            ScrollBar_ScrollUp(&hud->scrollBar, 1);
    }
}

static inline void UpdateSupportLayout(BattleHud *hud)
{
    if (BattleHud_CountSupport(hud->supportKind) > 0) {
        Vec2A p;
        p.x = 0.0f;
        p.y = hud->supportRow[hud->supportKind] * 21;
        Layout_SetPartOffset(&hud->supportLayout, 2, (const Vec2 *)&p);
    }
    int ia = 0x1F40072;
    int ib = 0x1F400BA;
    if (hud->supportKind == 0) {
        ia = 0x1F40070;
        ib = 0x1F400B8;
    } else if (hud->supportKind == 1) {
        ia = 0x1F40071;
        ib = 0x1F400B9;
    }
    Layout_SetPartNamed(&hud->supportLayout, s_btl_spt_00, ia);
    Layout_SetPartNamed(&hud->supportLayout, s_btl_spt_01, ib);
    Layout_Update(&hud->supportLayout);
    MenuIndicator_Update(&hud->indicator);
    ScrollBar_Update(&hud->scrollBar);
}

static inline void CheckSupportCost(Battle *battle, int id, bool &over, int &cost, int &can)
{
    if (SkillData_Get04(id) == 3)
        can = Battle_CanUseHougu(0);
    if (can) {
        SpendMp(battle, -Battle_GetCmdMpCost(battle, 0, battle->actionIdx));
        if (BattleCmd_IsHougu(IntAt(battle->side[0].cmd, battle->actionIdx)) && battle->side[0].houguCount > 0)
            battle->side[0].houguCount--;
    }
    if (BattleUnit_Mp(0) - cost < 0) {
        cost = 0;
        over = true;
    }
}

static inline void SwitchSupportKind(BattleHud *hud)
{
    if (IsPressed(PAD_L) || IsPressed(PAD_LEFT)) {
        if (--hud->supportKind < 0)
            hud->supportKind = 2;
    } else if (IsPressed(PAD_R) || IsPressed(PAD_RIGHT)) {
        if (++hud->supportKind >= 3)
            hud->supportKind = 0;
    }
    g_BattleHelpVisible = 0;
    Play(15, false);
}

FORCE_INLINE void ConfirmSupport(BattleHud *hud)
{
    bool err = false, ok = false;
    if (BattleHud_CountSupport(hud->supportKind) > 0) {
        bool done = false;
        if (hud->supportKind == 0) {
            Battle *battle = Battle_Get();
            if (battle) {
                BattleUnit *unit = RawUnit(battle->units, 0);
                int id = Chara_GetSkill(unit->actor, hud->supportSkillSlot, 1, 0);
                if (hud->supportCursor[hud->supportKind] != -1 && id != -1) {
                    bool over = false;
                    int cost = Skill_GetMpCost(id, unit->actor, false);
                    int can = 1;
                    CheckSupportCost(battle, id, over, cost, can);
                    if (can) {
                        int kind = BATTLE_CMD_HOUGU;
                        if (SkillData_Get04(id) != 3)
                            kind = BattleCmd_FromSkillSlot(hud->supportSkillSlot);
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
        } else if (hud->supportKind == 1) {
            Battle *battle = Battle_Get();
            if (battle) {
                BattleUnit *unit = RawUnit(battle->units, 2);
                if (unit) {
                    Addr id = Master_GetEquipSkill(unit->actor, hud->supportCursor[hud->supportKind], 0);
                    if (id != -1 && Skill_TryPayMp(id, unit->actor, false) && !Skill_IsBlocked(id)) {
                        UseSupport(battle, 1, -1, -1, id);
                        done = true;
                        ok = true;
                    } else {
                        err = true;
                    }
                }
            }
        } else if (hud->supportKind == 2) {
            if (Flag_Get(FLAG_ITEMS_LOCKED)) {
                err = true;
            } else {
                ItemParam *item = (ItemParam *)Item_GetOwnedInCategory(hud->supportCursor[hud->supportKind], 0, 0);
                if (item) {
                    Battle *battle = Battle_Get();
                    if (battle)
                        UseSupport(battle, 0, item->category, item->id, -1);
                    done = true;
                    ok = true;
                }
            }
        }
        if (done) {
            Layout_PlayMotion(&hud->supportLayout, 7, 1, 0);
            Pad_Clear((PadRepeat *)&g_Pad);
        }
    } else {
        err = true;
    }
    if (ok)
        Play(3, true);
    else if (err)
        Play(7, true);
}

void BattleHud_UpdateSupport(BattleHud *hud)
{
    g_HudMpDrain = 0.0f;
    int n = hud->supportKind;
    if (hud->supportLayout.motion == 6) {
        if (Layout_IsMotionStop(&hud->supportLayout)) {
            if (IsPressed(PAD_CROSS)) {
                Layout_PlayMotion(&hud->supportLayout, 7, 1, 0);
                Pad_Clear((PadRepeat *)&g_Pad);
                Play(5, true);
            } else if (IsPressed(PAD_L) || IsPressed(PAD_R) || IsPressed(PAD_LEFT) || IsPressed(PAD_RIGHT)) {
                ScrollBarState *old = &hud->scrollStates[n];
                SwitchSupportKind(hud);
                Vec2A p;
                p.x = 0.0f;
                p.y = hud->supportRow[hud->supportKind] * 21;
                Layout_SetPartOffset(&hud->supportLayout, 2, (const Vec2 *)&p);
                if (!hud->scrollStates[hud->supportKind].enabled) {
                    ScrollBarState t, r;
                    ScrollBarState_Assign(&r, &hud->scrollBar.current);
                    t = r;
                    *old = t;
                    ScrollBarState_Dtor(&t, 2);
                    int supportCount = BattleHud_CountSupport(hud->supportKind);
                    ScrollBar_SetupEx(
                        &hud->scrollBar, 126.0f, supportCount * 21, 0xFF92C928, supportCount, 0xFF293E00, 0, 14);
                } else {
                    ScrollBarState t, r;
                    ScrollBarState_Assign(&r, &hud->scrollBar.current);
                    t = r;
                    *old = t;
                    ScrollBarState_Dtor(&t, 2);
                    ScrollBarState_Copy(&hud->scrollBar.current, &hud->scrollStates[hud->supportKind]);
                }
            } else if (IsPressed(PAD_CIRCLE)) {
                ConfirmSupport(hud);
            } else {
                int old = hud->supportCursor[hud->supportKind];
                MoveSupportCursor(hud, old);
            }
        }
    } else if (hud->supportLayout.motion == 7) {
        if (Layout_IsMotionStop(&hud->supportLayout)) {
            BattleHud_OpenSupport(hud, false);
            for (int i = 0; i < 3; i++)
                hud->scrollStates[i].enabled = 0;
        }
    }
    UpdateSupportLayout(hud);
}

inline void PlayHudSe(int id, bool isCommon, int volume)
{
    Sound_PlaySeIndex(g_Sound, id, isCommon, 0, volume, 0x40);
}

void BattleHud_UpdateResult(BattleHud *hud)
{
    if (hud->resultPage == 0) {
        int ok = 0;
        int snd = 0;
        int resultState = hud->resultState;
        if (resultState == 0) {
            BattleHud_LoadResult(hud);
            hud->resultState = 1;
        } else if (resultState == 1) {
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
        } else if (resultState == 2)
            ok = 1;
        else if (resultState == 3) {
            if (!Layout_IsMotionStop(&hud->resultLayout))
                ok = 0;
            else {
                resultState = 2;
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
                PlayHudSe(8, true, 0x7F);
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
            PlayHudSe(9, true, 0x40);
        if (snd) {
            g_ResultHasMoney = 0;
            PlayHudSe(0xB, true, 0x40);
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
            PlayHudSe(0x4C, false, 0x7F);
            hud->supportFlags &= ~HUD_NEW_SKILL_SOUND_WAITS;
            hud->resultTimer = 0;
        } else
            hud->resultTimer++;
    }
}

inline BattleUnit *At(BattleUnit *battleUnit, int i)
{
    REF(BattleUnit) *p = ((REF(BattleUnit) *)&battleUnit->actor);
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

inline float GetExpRate(const BattleHud *hud)
{
    if (g_Save.nextExp <= 0 || hud->resultState == 3 || hud->resultLevel >= 99)
        return 1.0f;
    int need = Level_GetNextExp(hud->resultLevel);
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
                st.b = Chara_GetMaxMp(At(battle->units, 2)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 0);
        st.a = hud->prevMaxHp;
        st.b = 0;
        {
            Battle *battle = Battle_Get();
            if (battle)
                st.b = Chara_GetMaxHp(At(battle->units, 0)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 1);
        st.a = hud->prevMaxMp;
        st.b = 0;
        {
            Battle *battle = Battle_Get();
            if (battle)
                st.b = Chara_GetMaxMp(At(battle->units, 0)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 2);
        st.a = hud->oldParamPoints;
        st.b = g_Save.paramPoints;
        BattleHud_DrawResultRow(hud, (int *)&st, 3);
    }
}

FORCE_INLINE void DrawRewards(BattleHud *hud, Pos3 &pos, Layout *layout, LayoutColor &color)
{
    BattleHud_DrawSevenDigits(hud->resultMoney, (int)pos.x, (int)pos.y, (color.a << 24) | 0xFFFFFF, 1);
    if (hud->dropCategory != -1 && hud->dropItem != -1) {
        char buf[0x100];
        int texture;
        ItemParam *item = Item_Find(hud->dropCategory, hud->dropItem);
        if (item) {
            texture = 0x1340006;
            sprintf(buf, s_fmt_s_2, item->name);
        } else {
            ItemParam *named = (ItemParam *)Equip_Find(hud->dropCategory, hud->dropItem);
            texture = 0x1340005;
            if (named)
                sprintf(buf, s_fmt_s_2, named->name);
            else
                sprintf(buf, s_not_an_item);
        }
        Layout_ShowPart(layout, g_ResultParts[11], true);
        Layout_ShowPart(layout, 0x18, true);
        Layout_ShowPart(layout, 0x19, true);
        Layout_SetPart(layout, g_ResultParts[11], texture);
        Layout_ReadPartPos3(layout, g_ResultParts[12], (Vec4 *)&pos);
        color = Layout_GetPartColor(layout, g_ResultParts[12]);
        Text_Draw(
            pos.x, pos.y + 8.0f, 1.0f, 1.0f, 15, 15, buf, 0, (color.a << 24) | 0xFFFFFF, 0, 0x200000, 0, 13, 0, 0);
        if (g_ResultPhase == 0 && color.a >= 255) {
            Play(0x17, true);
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
        const char *part = g_ResultPartNames[31];
        if (part) {
            int texture = Skill_GetIcon(hud->newSkill);
            Pos2 iconPos(0.0f, 0.0f);
            Layout_ReadPartPos(layout, part, iconPos);
            LayoutColor iconColor = Layout_GetPartColorNamed(layout, part);
            BattleHud_DrawSprite(
                iconPos.x, iconPos.y, 1.0f, 1.0f, 0.0f, iconColor.word, 0, 0, texture, 0, 13, true, true);
        }
        part = g_ResultPartNames[32];
        if (part) {
            const char *iconColor = ChaData_Text0(hud->newSkill);
            if (iconColor) {
                Pos2 at(0.0f, g_LayoutTextScale.y * 0.5f);
                Layout_DrawTextNamed(layout, part, &g_LayoutTextScale, iconColor, (const Vec2 *)&at, 0, 3, -1, 0);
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
    Layout_ReadPartPos3(layout, g_ResultParts[14], (Vec4 *)&pos);
    color = Layout_GetPartColor(layout, g_ResultParts[14]);
    float rate = GetExpRate(hud) * 86.0f;
    BattleHud_DrawImageRect((color.a << 24) | 0xFFF9C0, -1, 0, 0, 13, pos.x, pos.y, rate, 5.0f, 0.0f, 0.0f);
    DrawParamPage(hud);
}

void BattleHud_DrawResult(BattleHud *hud)
{
    if (hud->resultState <= 0)
        return;
    FadeRect_Draw((FadeRect *)hud->resultFade);
    Pos3 pos(0.0f, 0.0f, 0.0f);
    BattleHud_SetResultLevels(hud, hud->resultLevel, hud->prevLevel);
    Layout *layout = &hud->resultLayout;
    Layout_ReadPartPos3(layout, g_ResultParts[4], (Vec4 *)&pos);
    LayoutColor color = Layout_GetPartColor(layout, g_ResultParts[4]);
    char name[0x100];
    sprintf(name, s_fmt_s_s_2, g_Save.familyName, &g_Save.givenName);
    Text_Draw(pos.x - 8.0f, pos.y, 1.0f, 1.0f, 15, 15, name, 0, (color.a << 24) | 0xFFFFFF, 0, 0x200000, 0, 13, 0, 0);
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
    Layout_ReadPartPos3(layout, g_ResultParts[9], (Vec4 *)&pos);
    color = Layout_GetPartColor(layout, g_ResultParts[9]);
    BattleHud_DrawFiveDigits(g_Save.nextExp, (int)pos.x, (int)pos.y, (color.a << 24) | 0xFFFFFF, 0);
    Layout_ReadPartPos3(layout, g_ResultParts[10], (Vec4 *)&pos);
    color = Layout_GetPartColor(layout, g_ResultParts[10]);
    BattleHud_DrawFiveDigits(hud->resultExp, (int)pos.x, (int)pos.y, (color.a << 24) | 0xFFFFFF, 1);
    Layout_ReadPartPos3(layout, g_ResultParts[7], (Vec4 *)&pos);
    color = Layout_GetPartColor(layout, g_ResultParts[7]);
    BattleHud_DrawSevenDigits(
        g_Save.money, (int)pos.x, (int)pos.y, (color.a << 24) | (color.b << 16) | (color.g << 8) | color.r, 0);
    Layout_ReadPartPos3(layout, g_ResultParts[8], (Vec4 *)&pos);
    color = Layout_GetPartColor(layout, g_ResultParts[8]);
    DrawRewards(hud, pos, layout, color);
    if (hud->resultState == 4 || hud->resultState == 5) {
        Layout_ReadPartPos3(layout, g_ResultParts[13], (Vec4 *)&pos);
        color = Layout_GetPartColor(layout, g_ResultParts[13]);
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

static inline void DrawSupportOverlay(BattleHud *hud, const LayoutColor &color)
{
    if (BattleHud_CountSupport(hud->supportKind) <= 0) {
        Pos3 w(0.0f, 0.0f, 0.0f);
        LayoutColor d;
        Layout_ReadPartPosColor(&hud->supportLayout, 4, (Vec4 *)&w, &d);
        unsigned int k = (d.a << 24) | 0xFFFFFF;
        Text_DrawFormatted(w.x + 60.0f, w.y + 4.0f + 8.0f, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, "-NO DATA-", 16, k, 0,
            0x200000, 0, 14, 0, 0);
    }
    {
        Pos2 cur(0.0f, 0.0f);
        Layout_ReadPartPos(&hud->supportLayout, s_csr, cur);
        cur.y += (float)(hud->supportRow[hud->supportKind] * 21);
        SetAlpha(&hud->indicator, color);
        (*(Pos2 *)&hud->indicator.pos) = cur;
    }
    MenuIndicator_Draw(&hud->indicator);
    if ((hud->supportKind == 0 || hud->supportKind == 2) && BattleHud_CountSupport(hud->supportKind) >= 1) {
        Pos3 w(0.0f, 0.0f, 0.0f);
        LayoutColor d;
        Layout_ReadPartPosColor(&hud->supportLayout, 4, (Vec4 *)&w, &d);
        ScrollBar_SetAlpha(&hud->scrollBar, d.a);
        Pos2 pos(0.0f, 0.0f);
        Layout_ReadPartPos(&hud->supportLayout, s_shar_32x32_02, pos);
        ScrollBar_SetPos(&hud->scrollBar, &pos);
        ScrollBar_Draw(&hud->scrollBar);
    }
    Layout_Draw(&hud->supportLayout);
}

void BattleHud_DrawSupport(BattleHud *hud)
{
    BattleHud_FillRect(0xC8000000, -1, 0, 13, 0.0f, 0.0f, 480.0f, 272.0f);
    Pos3 listPos(0.0f, 0.0f, 0.0f);
    LayoutColor color;
    Layout_ReadPartPosColor(&hud->supportLayout, 4, (Vec4 *)&listPos, &color);
    Layout_SetPriority(&hud->supportLayout, 14);
    Layout_ShowPartNamed(&hud->supportLayout, s_shar_32x32_00, false);
    Layout_ShowPartNamed(&hud->supportLayout, s_mst_mpgage, false);
    Layout_ShowPartNamed(&hud->supportLayout, s_master_2, false);
    Layout_ShowPartNamed(&hud->supportLayout, s_mst_mp, false);
    if (0 == hud->supportKind) {
        BattleUnit *unit = 0;
        Battle *battle = 0;
        battle = Battle_Get();
        if (battle) {
            REF(BattleUnit) *units = battle->units;
            unit = units[0];
        }
        Actor *actor = 0;
        if (unit)
            actor = unit->actor;
        Actor *owner = actor;
        Pos2 size(15.0f, 15.0f);
        Pos2 *sizePtr = &size;
        Pos2 unused;
        int skillCount = ClampRows(Battle_CountUnitSkills(0), 0, 6);
        int z = 0;
        bool empty = true;
        Pos2 framePos(0.0f, 0.0f);
        Layout_ReadPartPos(&hud->supportLayout, s_mp, framePos);
        Pos2 costPos(0.0f, 0.0f);
        Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_no_00), (Vec2 *)&costPos);
        Pos2 iconPos(0.0f, 0.0f);
        Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_icon), (Vec2 *)&iconPos);
        Pos2 namePos(0.0f, 0.0f);
        Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_font), (Vec2 *)&namePos);
        for (int i = 0; skillCount > i; z++) {
            int top = hud->supportCursor[hud->supportKind] - hud->supportRow[hud->supportKind];
            int id = -1;
            if (actor)
                id = Chara_GetSkill(owner, top + z, 1, 0);
            if (id == -1)
                continue;
            int color2 = (color.a << 24) | 0xF0F0F0, col2 = (color.a << 24) | 0xFFFFFF;
            int mp = BattleUnit_Mp(0);
            int cost = Skill_GetMpCost(id, owner, false);
            if (hud->supportRow[hud->supportKind] == i)
                color2 = (color.a << 24) | 0x48300D;
            if (mp - cost < 0)
                color2 = (color.a << 24) | 0x6464E1;
            else if (SkillData_Get04(id) == 3 && !Battle_CanUseHougu(0)) {
                col2 = (color.a << 24) | 0x969696;
                color2 = col2;
            }
            BattleHud_DrawSprite(
                framePos.x, framePos.y + (float)(i * 21), 1.0f, 1.0f, 0.0f, color2, 0, 0, 0x1090020, 0, 15, true, true);
            BattleHud_DrawSkillRow((int)iconPos.x, (int)iconPos.y, (int)namePos.x, (int)namePos.y, (int)costPos.x,
                (int)costPos.y, id, color2, i, owner, hud->supportRow[hud->supportKind] == i, col2);
            i++;
            empty = false;
        }
        if (empty) {
            g_BattleHelpVisible = true;
            g_BattleHelpMode = 0;
            g_BattleHelpMode |= 0x10;
        }
    } else if (hud->supportKind == 1)
        BattleHud_DrawSkillList(hud);
    else
        BattleHud_DrawItemList(hud);
    DrawSupportOverlay(hud, color);
}
