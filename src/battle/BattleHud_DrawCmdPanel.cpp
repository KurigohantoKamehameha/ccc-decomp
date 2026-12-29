#include "game/battle_hud.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_hud_globals.h"
#include "game/layout_funcs.h"
#include "game/mob.h"

struct Act {
    int type, f4, f8, kind;
};

struct Osc {
    float v;

    float Get() const
    {
        const Osc *o = this;
        return o->v;
    }

    int Val(int up, float lo, float hi) const
    {
        int r;
        if (up)
            r = (int)(Get() * (hi - lo) + lo);
        else
            r = (int)(Get() * (lo - hi) + hi);
        return r;
    }
};

struct Side {
    int hand[6];
    char p18[0x18];
    bool used[6];
    char p36[6];
    bool paralyzed[6];
    char p42[6];
    int pickedCmd;
    char p4C[0xAC];
    int supportAction;
    Act act;
};

struct Unit {
    char p0[0x158];
    int statusMask;
    char p15C[0x20];
    int f17C;

    int Lim() const { return f17C; }

    bool Is(int m) const { return (statusMask & m) != 0; }
};

struct Battle {
    char p0[0xF4];
    Unit *units[4];
    Side side[2];
    char p31C[8];
    int f324;
};

inline Side *Sides(Battle *self)
{
    return self->side;
}

inline Unit *Get(const Battle *self, int i)
{
    return (i < 0 || i >= 4) ? 0 : self->units[i];
}

inline int Turn(const Battle *self)
{
    return self->f324;
}

inline const Act &RA(const Battle *self, int i)
{
    return *(const Act *)((const char *)self + 0x200 + i * 0x10C);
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
void Layout_ReadPartPosColor(void *, int, Pos3 *, LayoutColor *);
Battle *Battle_Get(void);
Unit *Battle_GetPlayerUnit(int);
int BattleHud_DrawSprite(
    float, float, float, float, float, unsigned int, int, int, int, int, int, unsigned char, unsigned char);
bool Battle_HasExtraSkillAt(Battle *, int);
unsigned char BattleHud_IsCmdPanelReady(void *);
int Battle_JudgeCmds(Battle *, int *);
LayoutColor BattleHud_GetCmdColor(void *, int, int);
}

inline int IH(const Side *side, int k, int i)
{
    return side[k].hand[i];
}

inline bool II(const Side *side, int k, int i)
{
    return side[k].used[i];
}

inline bool IU(const Side *side, int k, int i)
{
    return side[k].paralyzed[i];
}

inline int TyP(const Act *actor)
{
    return actor->type;
}

inline Act Vp(const Act *actor)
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
    Layout_ReadPartPosColor((BattleHud *)hud, ((const MsgTail *)((MsgTable *)g_BattleHudCmdParts))->v[0], &pos, &col);
    Battle *b = Battle_Get();
    if (!b)
        return;
    Unit *unit = Battle_GetPlayerUnit(0);
    if (!unit)
        return;
    bool tg = unit->Is(8);
    Layout_ShowPartNamed((Layout *)((BattleHud *)hud), s_seal_02, tg);
    Side *side = Sides(b);
    Pos3 base;
    Pos3 *bp = &base;
    base.x = 0.0f;
    base.y = 0.0f;
    for (int i = 0; i < 3; i++) {
        bool on = false, fl = false;
        if (i == 0) {
            on = side[0].pickedCmd == 1;
            if (unit) {
                fl = unit->Is(2);
                Layout_ShowPartNamed((Layout *)((BattleHud *)hud), s_seal_01_01, fl);
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos((Layout *)((BattleHud *)hud),
                    Layout_FindPart((BattleHud *)hud, (int)g_CmdPanelIcon00Part), (Vec2 *)&p);
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_CmdPanelIcon00Part);
                BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F4002E, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), s_btl_slt_08, 0x1F4006D);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos(
                        (Layout *)((BattleHud *)hud), Layout_FindPart((BattleHud *)hud, (int)s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x - 32.0f;
                    base.y = q.y + 14.0f;
                }
            }
        } else if (i == 1) {
            on = side[0].pickedCmd == 2;
            if (unit) {
                fl = unit->Is(1);
                Layout_ShowPartNamed((Layout *)((BattleHud *)hud), s_seal_01_02, fl);
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos((Layout *)((BattleHud *)hud),
                    Layout_FindPart((BattleHud *)hud, (int)g_CmdPanelIcon02Part), (Vec2 *)&p);
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_CmdPanelIcon02Part);
                BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F40030, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), s_btl_slt_08, 0x1F4006F);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos(
                        (Layout *)((BattleHud *)hud), Layout_FindPart((BattleHud *)hud, (int)s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x - 1.0f;
                    base.y = q.y - 31.0f;
                }
            }
        } else if (i == 2) {
            on = side[0].pickedCmd == 3;
            if (unit) {
                fl = unit->Is(4);
                Layout_ShowPartNamed((Layout *)((BattleHud *)hud), s_seal_01_00, fl);
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos((Layout *)((BattleHud *)hud),
                    Layout_FindPart((BattleHud *)hud, (int)g_CmdPanelIcon01Part), (Vec2 *)&p);
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_CmdPanelIcon01Part);
                BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, 0x1F4002F, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), s_btl_slt_08, 0x1F4006E);
                    Pos3 q;
                    q.x = 0.0f;
                    q.y = 0.0f;
                    Layout_GetPartPos(
                        (Layout *)((BattleHud *)hud), Layout_FindPart((BattleHud *)hud, (int)s_btl_slt_01), (Vec2 *)&q);
                    base.x = q.x + 29.0f;
                    base.y = q.y + 14.0f;
                }
            }
        }
        if (on) {
            int al = (*(Osc *)&((BattleHud *)hud)->blinkTimer[1]).Val(((BattleHud *)hud)->blinkOn[1], 0.0f, 255.0f);
            if (fl)
                BattleHud_DrawSprite(
                    base.x, base.y, 1.0f, 1.0f, 0.0f, al << 24 | 0xFF5D9C, 0x100, 0, 0x1F4006A, 0, 12, true, true);
            else
                BattleHud_DrawSprite(
                    base.x, base.y, 1.0f, 1.0f, 0.0f, al << 24 | 0x9196FF, 0x100, 0, 0x1F4006A, 0, 12, true, true);
        }
    }
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdIconParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[i], -1);
    for (unsigned int i = 0; i < 6; i++)
        Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdParts[i], -1);
    int idx = ((BattleHud *)hud)->lastActionIdx;
    if (idx < 0)
        idx = 0;
    else if (idx >= sizeof(g_CmdPanelCountImages) / sizeof(g_CmdPanelCountImages[0]))
        idx = 5;
    Layout_SetPartNamed((Layout *)((BattleHud *)hud), s_btl_no_03_00, g_CmdPanelCountImages[idx]);
    Layout_ReadPartPosColor((BattleHud *)hud, ((MsgTable *)g_BattleHudCmdParts)->a[4], &pos, &col);
    if (unit && unit->Is(8))
        BattleHud_DrawSprite(pos.x - 109.0f, pos.y + 55.0f, 1.0f, 1.0f, 0.0f, col.a << 24 | 0xFFFFFF, 0x100, 0,
            0x1F400AB, 0, 12, true, true);
    int cnt = 0;
    for (int n = 0; n < 6; n++) {
        Side *sd = side;
        bool cur = n == Turn(b);
        bool ex;
        int hand[2];
        bool hid[2];
        bool hit[2];
        bool miss[2];
        const Act *q = 0;
        for (int k = 0; k < 2; k++) {
            hand[k] = IH(sd, k, n);
            hid[k] = k == 1 ? II(sd, k, n) : false;
            hit[k] = false;
            miss[k] = false;
            ex = Battle_HasExtraSkillAt(b, n);
            if (sd[k].supportAction == n) {
                q = &RA(b, k);
                int ty = TyP(q);
                Act act = Vp(q);
                if (ty == 0)
                    hit[k] = true;
                else if (ty == 1)
                    miss[k] = true;
            }
            if (((BattleHud *)hud)->revealing && k == 1 && !hid[k]) {
                if (((BattleHud *)hud)->revealIndex < cnt)
                    hid[k] = true;
                cnt++;
            }
        }
        const Act *last = q;
        if (cur && !(((BattleHud *)hud)->supportFlags & 1) && BattleHud_IsCmdPanelReady((BattleHud *)hud)) {
            Pos3 p;
            p.x = 0.0f;
            p.y = 0.0f;
            Layout_GetPartPos(
                (Layout *)((BattleHud *)hud), Layout_FindPart((BattleHud *)hud, (int)s_btl_csr_00), (Vec2 *)&p);
            p.y += n * 32.0f;
            LayoutColor c;
            c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), s_btl_csr_00);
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
            Unit *u = Get(b, j);
            Unit *v = u;
            if (j == 0) {
                Pos3 p;
                p.x = 0.0f;
                p.y = 0.0f;
                Layout_GetPartPos(
                    (Layout *)((BattleHud *)hud), Layout_FindPart((BattleHud *)hud, (int)s_cdc_icon_pc), (Vec2 *)&p);
                p.y += n * 32.0f;
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), s_cdc_icon_pc);
                Pos3 q;
                q.x = 0.0f;
                q.y = 0.0f;
                Layout_GetPartPos(
                    (Layout *)((BattleHud *)hud), Layout_FindPart((BattleHud *)hud, (int)s_cdc_bg_pc), (Vec2 *)&q);
                q.y += n * 32.0f;
                LayoutColor d;
                d = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), s_cdc_bg_pc);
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
                Layout_GetPartPos(
                    (Layout *)((BattleHud *)hud), Layout_FindPart((BattleHud *)hud, (int)s_cdc_icon_enm), (Vec2 *)&p);
                p.y += n * 32.0f;
                LayoutColor c;
                c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), s_cdc_icon_enm);
                Pos3 q;
                q.x = 0.0f;
                q.y = 0.0f;
                Layout_GetPartPos(
                    (Layout *)((BattleHud *)hud), Layout_FindPart((BattleHud *)hud, (int)s_cdc_bg_enm), (Vec2 *)&q);
                q.y += n * 32.0f;
                LayoutColor d;
                d = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), s_cdc_bg_enm);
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
                    Layout_GetPartPos((Layout *)((BattleHud *)hud),
                        Layout_FindPart((BattleHud *)hud, (int)s_btl_sign_00), (Vec2 *)&p);
                    p.y += n * 32.0f;
                    LayoutColor t;
                    t = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), s_btl_sign_00);
                    c.a = t.a;
                    if (g_CmdPanelPriority == 0)
                        g_CmdPanelPriority = Layout_GetPartPriorityNamed((Layout *)((BattleHud *)hud), s_btl_sign_00);
                    BattleHud_DrawSprite(
                        p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, tex, 0, g_CmdPanelPriority, true, true);
                }
            }
            if (!hid[j] && BattleCmd_IsHougu(hand[j])) {
                if (j == 1) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_EnemyCmdBgParts[n]);
                    c = BattleHud_GetCmdColor((BattleHud *)hud, 7, c.a);
                    Layout_SetPartColorNamed((Layout *)((BattleHud *)hud), g_EnemyCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[n], 0x1F40032);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdParts[n], 0x1F40019);
                } else if (j == 0) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_PlayerCmdBgParts[n]);
                    c = BattleHud_GetCmdColor((BattleHud *)hud, 7, c.a);
                    Layout_SetPartColorNamed((Layout *)((BattleHud *)hud), g_PlayerCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdIconParts[n], 0x1F40032);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdParts[n], 0x1F40019);
                }
            } else if (!hid[j] && BattleCmd_IsSkill(hand[j])) {
                if (j == 1) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_EnemyCmdBgParts[n]);
                    c = BattleHud_GetCmdColor((BattleHud *)hud, 6, c.a);
                    Layout_SetPartColorNamed((Layout *)((BattleHud *)hud), g_EnemyCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[n], 0x1F40032);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdParts[n], 0x1F40018);
                } else if (j == 0) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_PlayerCmdBgParts[n]);
                    c = BattleHud_GetCmdColor((BattleHud *)hud, 6, c.a);
                    Layout_SetPartColorNamed((Layout *)((BattleHud *)hud), g_PlayerCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdIconParts[n], 0x1F40032);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdParts[n], 0x1F40018);
                }
            } else {
                if (j == 1) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_EnemyCmdBgParts[n]);
                    if (res == 0)
                        c = BattleHud_GetCmdColor((BattleHud *)hud, 2, c.a);
                    else if (res == 1)
                        c = BattleHud_GetCmdColor((BattleHud *)hud, 1, c.a);
                    else if (res == 2)
                        c = BattleHud_GetCmdColor((BattleHud *)hud, 3, c.a);
                    else
                        c = BattleHud_GetCmdColor((BattleHud *)hud, 4, c.a);
                    Layout_SetPartColorNamed((Layout *)((BattleHud *)hud), g_EnemyCmdBgParts[n], c);
                    if (hid[1]) {
                        Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[n], 0x1F40045);
                        Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdParts[n], 0x1F400BB);
                    } else {
                        switch (hand[j]) {
                        case 0:
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[n], 0x1F40035);
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdParts[n], 0x1F4001A);
                            break;
                        case 3:
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[n], 0x1F4002F);
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdParts[n], 0x1F40016);
                            break;
                        case 1:
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[n], 0x1F4002E);
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdParts[n], 0x1F40015);
                            break;
                        case 2:
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[n], 0x1F40030);
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdParts[n], 0x1F40017);
                            break;
                        }
                    }
                } else if (j == 0) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_PlayerCmdBgParts[n]);
                    if (res == 0)
                        c = BattleHud_GetCmdColor((BattleHud *)hud, 1, c.a);
                    else if (res == 1)
                        c = BattleHud_GetCmdColor((BattleHud *)hud, 2, c.a);
                    else if (res == 2)
                        c = BattleHud_GetCmdColor((BattleHud *)hud, 3, c.a);
                    else
                        c = BattleHud_GetCmdColor((BattleHud *)hud, 4, c.a);
                    Layout_SetPartColorNamed((Layout *)((BattleHud *)hud), g_PlayerCmdBgParts[n], c);
                    if (hid[0]) {
                        Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdIconParts[n], 0x1F40045);
                        Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdParts[n], 0x1F400BB);
                    } else {
                        switch (hand[j]) {
                        case 1:
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdIconParts[n], 0x1F4002E);
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdParts[n], 0x1F40015);
                            break;
                        case 3:
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdIconParts[n], 0x1F4002F);
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdParts[n], 0x1F40016);
                            break;
                        case 2:
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdIconParts[n], 0x1F40030);
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdParts[n], 0x1F40017);
                            break;
                        default:
                            Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdParts[n], 0x1F400BB);
                            break;
                        }
                    }
                }
            }
            if (IU(side, j, n) || (u && n < v->Lim())) {
                if (j == 1) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_EnemyCmdBgParts[n]);
                    c = BattleHud_GetCmdColor((BattleHud *)hud, 8, c.a);
                    Layout_SetPartColorNamed((Layout *)((BattleHud *)hud), g_EnemyCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_EnemyCmdIconParts[n], mark);
                } else if (j == 0) {
                    LayoutColor c;
                    c = Layout_GetPartColorNamed((Layout *)((BattleHud *)hud), g_PlayerCmdBgParts[n]);
                    c = BattleHud_GetCmdColor((BattleHud *)hud, 8, c.a);
                    Layout_SetPartColorNamed((Layout *)((BattleHud *)hud), g_PlayerCmdBgParts[n], c);
                    Layout_SetPartNamed((Layout *)((BattleHud *)hud), g_PlayerCmdIconParts[n], mark);
                }
            }
        }
    }
}
