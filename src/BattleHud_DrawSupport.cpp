#include "game/battle.h"
#include "game/layout.h"
#include "game/vec_copy.h"

union LocalColor {
    struct {
        unsigned char r, g, b, a;
    };

    int v;

    LocalColor() {}
};
struct Actor;

struct Node {
    Actor *a;
};

struct LocalList {
    Node *head;

    Node *Head() { return head; }
};

extern "C" {
void BattleHud_FillRect(unsigned int, int, int, int, float, float, float, float);
void Layout_ReadPartPosColor(void *, int, Pos3 *, LocalColor *);
void Layout_SetPriority(void *, int);
void Layout_ShowPartNamed(void *, const char *, bool);
extern const char s_shar_32x32_00[1], s_mst_mpgage[1], s_master_2[1], s_mst_mp[1], s_mp[1], s_list_no_00[1], s_icon[1],
    s_list_font[1], D_089A7898[1], s_csr[1], s_shar_32x32_02[1];
int Battle_CountUnitSkills(int);
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, Pos2 *);
int Chara_GetSkill(Actor *, int, int, int);
int BattleUnit_Mp(int);
int Skill_GetMpCost(int, Actor *, bool);
short SkillData_Get04(int);
bool Battle_CanUseHougu(int);
int BattleHud_DrawSprite(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
void BattleHud_DrawSkillRow(int, int, int, int, int, int, int, int, int, Actor *, bool, int);
extern bool g_BattleHelpVisible;
extern int g_BattleHelpMode;
int BattleHud_CountSupport(int);
void Text_DrawFormatted(
    float, float, float, float, int, int, int, int, int, int, const char *, int, int, int, int, int, int, int, int);
void Layout_SetPartAlpha(void *, int, LocalColor);
void MenuIndicator_Draw(void *);
void ScrollBar_SetAlpha(void *, int);
void ScrollBar_SetPos(void *, const Pos2 *);
void ScrollBar_Draw(void *);
void Layout_Draw(void *);
}

struct LayoutView : Layout {
    void SetC(LocalColor c)
    {
        for (int i = 0; i < partCount; i++)
            Layout_SetPartAlpha(this, i, c);
    }
};

struct S {
    char p[0x60];
    char l60[0x794];
    int supportKind;
    int supportCursor[3];
    int supportRow[3];
    char q[0x110];
    LayoutView ind;
    char scrollBar[0x40];
};

extern "C" {
void BattleHud_DrawSkillList(S *);
void BattleHud_DrawItemList(S *);
}

inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

extern "C" void BattleHud_DrawSupport(S *battleHud)
{
    BattleHud_FillRect(0xC8000000, -1, 0, 13, 0.0f, 0.0f, 480.0f, 272.0f);
    Pos3 v(0.0f, 0.0f, 0.0f);
    LocalColor c;
    Layout_ReadPartPosColor(battleHud->l60, 4, &v, &c);
    Layout_SetPriority(battleHud->l60, 14);
    Layout_ShowPartNamed(battleHud->l60, s_shar_32x32_00, false);
    Layout_ShowPartNamed(battleHud->l60, s_mst_mpgage, false);
    Layout_ShowPartNamed(battleHud->l60, s_master_2, false);
    Layout_ShowPartNamed(battleHud->l60, s_mst_mp, false);
    if (0 == battleHud->supportKind) {
        Node *nd = 0;
        Battle *b = 0;
        b = Battle_Get();
        if (b) {
            LocalList *l = ((LocalList *)b->units);
            nd = l->Head();
        }
        Actor *a = 0;
        if (nd)
            a = nd->a;
        Actor *me = a;
        Pos2 size(15.0f, 15.0f);
        Pos2 *ps = &size;
        Pos2 dum;
        int n = Clamp(Battle_CountUnitSkills(0), 0, 6);
        int z = 0;
        bool empty = true;
        Pos2 p60(0.0f, 0.0f);
        Layout_GetPartPos(battleHud->l60, Layout_FindPart(battleHud->l60, s_mp), &p60);
        Pos2 p70(0.0f, 0.0f);
        Layout_GetPartPos(battleHud->l60, Layout_FindPart(battleHud->l60, s_list_no_00), &p70);
        Pos2 p80(0.0f, 0.0f);
        Layout_GetPartPos(battleHud->l60, Layout_FindPart(battleHud->l60, s_icon), &p80);
        Pos2 p90(0.0f, 0.0f);
        Layout_GetPartPos(battleHud->l60, Layout_FindPart(battleHud->l60, s_list_font), &p90);
        for (int i = 0; n > i; z++) {
            int top = battleHud->supportCursor[battleHud->supportKind] - battleHud->supportRow[battleHud->supportKind];
            int id = -1;
            if (a)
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
    if (BattleHud_CountSupport(battleHud->supportKind) <= 0) {
        Pos3 w(0.0f, 0.0f, 0.0f);
        LocalColor d;
        Layout_ReadPartPosColor(battleHud->l60, 4, &w, &d);
        unsigned int k = (d.a << 24) | 0xFFFFFF;
        Text_DrawFormatted(w.x + 60.0f, w.y + 4.0f + 8.0f, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, D_089A7898, 16, k, 0,
            0x200000, 0, 14, 0, 0);
    }
    {
        Pos2 cur(0.0f, 0.0f);
        Layout_GetPartPos(battleHud->l60, Layout_FindPart(battleHud->l60, s_csr), &cur);
        cur.y += (float)(battleHud->supportRow[battleHud->supportKind] * 21);
        battleHud->ind.SetC(c);
        (*(Pos2 *)&battleHud->ind.pos) = cur;
    }
    MenuIndicator_Draw(&battleHud->ind);
    if ((battleHud->supportKind == 0 || battleHud->supportKind == 2) && BattleHud_CountSupport(battleHud->supportKind) >= 1) {
        Pos3 w(0.0f, 0.0f, 0.0f);
        LocalColor d;
        Layout_ReadPartPosColor(battleHud->l60, 4, &w, &d);
        ScrollBar_SetAlpha(battleHud->scrollBar, d.a);
        Pos2 q(0.0f, 0.0f);
        Layout_GetPartPos(battleHud->l60, Layout_FindPart(battleHud->l60, s_shar_32x32_02), &q);
        ScrollBar_SetPos(battleHud->scrollBar, &q);
        ScrollBar_Draw(battleHud->scrollBar);
    }
    Layout_Draw(battleHud->l60);
}
