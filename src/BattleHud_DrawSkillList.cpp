#include "game/vec.h"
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

extern "C" int BattleHud_DrawSprite(
    float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
struct Actor;

struct Hand {
    Actor *a;
};

struct Side {
    int actor, foe;
    Hand *master;
};

union Flags {
    int v;

    struct {
        int k;
    } b;
};

extern "C" {
void Layout_ReadPartPosColor(void *, int, Vec3A *, LocalColor *);
extern const char s_mp[1], s_list_no_00[1], s_icon[1], s_list_font[1], s_master_2[1], s_mst_mp[1], s_mst_mpgage[1];
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, Pos2 *);
LocalColor Layout_GetPartColorNamed(void *, const char *);
int Master_GetEquipSkill(Actor *, int, int);
int Skill_TryPayMp(int, void *, unsigned char);
int Skill_IsBlocked(int);
void BattleHud_DrawSkillRow(int, int, int, int, int, int, int, unsigned int, int, Actor *, unsigned char, int);
extern unsigned char g_BattleHelpVisible;
extern Flags g_BattleHelpMode;
int Chara_GetMp(Actor *);
int Chara_GetMaxMp(Actor *);
void BattleHud_DrawNumber4(int, int, int, LocalColor, int, int, int);
void BattleHud_DrawPercentBar(int, int, unsigned int, int, int, int, int, unsigned int, float, float);
}

extern "C" void BattleHud_DrawSkillList(BattleHud *hud)
{
    Battle *b = Battle_Get();
    if (!b)
        return;
    Side *sd = ((Side *)b->units);
    Hand *h = sd->master;
    if (!h)
        return;
    Vec3A v;
    LocalColor c;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Layout_ReadPartPosColor(((char *)&hud->supportLayout), 4, &v, &c);
    Pos2 icon(0.0f, 0.0f);
    Layout_GetPartPos(((char *)&hud->supportLayout), Layout_FindPart(((char *)&hud->supportLayout), s_mp), &icon);
    Pos2 cost(0.0f, 0.0f);
    Layout_GetPartPos(
        ((char *)&hud->supportLayout), Layout_FindPart(((char *)&hud->supportLayout), s_list_no_00), &cost);
    Pos2 ic(0.0f, 0.0f);
    Layout_GetPartPos(((char *)&hud->supportLayout), Layout_FindPart(((char *)&hud->supportLayout), s_icon), &ic);
    Pos2 name(0.0f, 0.0f);
    Layout_GetPartPos(
        ((char *)&hud->supportLayout), Layout_FindPart(((char *)&hud->supportLayout), s_list_font), &name);
    int top = hud->supportKind[hud->supportCursor] - hud->supportKind[hud->supportRow];
    int none = 1;
    for (int i = 0; i < 6; i++) {
        unsigned int col = (c.a << 24) | 0xF0F0F0;
        int idx = top;
        idx += i;
        int sk = Master_GetEquipSkill(h->a, (int)((unsigned int)top + i), 0);
        if (sk != -1) {
            if (hud->supportKind[hud->supportRow] == i)
                col = (c.a << 24) | 0x48300D;
            if (!Skill_TryPayMp(sk, h->a, 0))
                col = (c.a << 24) | 0x969696;
            if (Skill_IsBlocked(sk))
                col = (c.a << 24) | 0x969696;
            BattleHud_DrawSprite(
                icon.x, icon.y + (float)(i * 21), 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1090020, 0, 15, true, true);
            BattleHud_DrawSkillRow((int)ic.x, (int)ic.y, (int)name.x, (int)name.y, (int)cost.x, (int)cost.y, sk, col, i,
                h->a, hud->supportKind[hud->supportRow] == i, c.v);
            none = 0;
        }
    }
    if (none) {
        g_BattleHelpVisible = 1;
        g_BattleHelpMode.v = 0;
        g_BattleHelpMode.b.k = 16;
    }
    Layout_ReadPartPosColor(((char *)&hud->supportLayout), 0, &v, &c);
    Actor *a = h->a;
    int max = Chara_GetMp(a);
    int hp = Chara_GetMaxMp(a);
    int pct = 0;
    if (hp > 0)
        pct = (int)((float)max / (float)hp * 100.0f);
    Pos2 q(0.0f, 0.0f);
    Layout_GetPartPos(((char *)&hud->supportLayout), Layout_FindPart(((char *)&hud->supportLayout), s_master_2), &q);
    BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, (c.a << 24) | 0xFFFFFF, 0, 0, 0x1F40074, 0, 14, true, true);
    Pos2 num(0.0f, 0.0f);
    Layout_GetPartPos(((char *)&hud->supportLayout), Layout_FindPart(((char *)&hud->supportLayout), s_mst_mp), &num);
    c = Layout_GetPartColorNamed(((char *)&hud->supportLayout), s_mst_mp);
    BattleHud_DrawNumber4(max, (int)num.x, (int)num.y, c, 14, 0x1340016, 12);
    Pos2 bar(0.0f, 0.0f);
    Layout_GetPartPos(
        ((char *)&hud->supportLayout), Layout_FindPart(((char *)&hud->supportLayout), s_mst_mpgage), &bar);
    int bx = (int)bar.x, by = (int)bar.y;
    float fp = (float)pct;
    BattleHud_DrawPercentBar(bx, by, (c.a << 24) | 0xFFFFFF, 0x1F40028, 0, 0, 14, 0, fp, 0.0f);
}
