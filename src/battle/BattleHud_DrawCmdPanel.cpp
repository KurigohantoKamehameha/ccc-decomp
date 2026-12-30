#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_hud.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_hud_globals.h"
#include "game/layout_funcs.h"
#include "game/mob.h"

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

extern "C" {
extern const char s_seal_02[1], s_seal_01_01[1], s_btl_slt_08[1], s_btl_slt_01[1], s_seal_01_02[1], s_seal_01_00[1],
    s_btl_no_03_00[1], s_btl_csr_00[1], s_cdc_icon_pc[1], s_cdc_bg_pc[1], s_cdc_icon_enm[1], s_cdc_bg_enm[1],
    s_btl_sign_00[1];
extern const int g_CmdPanelCountImages[6];
extern const char *g_PlayerCmdIconParts[6], *g_PlayerCmdParts[6], *g_PlayerCmdBgParts[6], *g_EnemyCmdIconParts[6],
    *g_EnemyCmdParts[6], *g_EnemyCmdBgParts[6];
extern const char *g_CmdPanelIcon00Part, *g_CmdPanelIcon02Part, *g_CmdPanelIcon01Part;
extern int g_CmdPanelPriority;
}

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

extern "C" void BattleHud_DrawCmdPanel(BattleHud *hud)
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
        if (cur && !(hud->supportFlags & 1) && BattleHud_IsCmdPanelReady(hud)) {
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
