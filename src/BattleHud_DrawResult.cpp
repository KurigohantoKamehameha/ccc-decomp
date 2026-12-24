#include "game/vec.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/fade_rect_funcs.h"
#include "game/cha_data_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/sound_funcs.h"
#include "game/skill_funcs.h"
#include "game/chara_funcs.h"
#include "game/selection_parts.h"
#include "game/libc_funcs.h"
#include "game/chara_assets_funcs.h"
#include "game/battle_funcs.h"
#include "game/equip_funcs.h"
#include "game/item_funcs.h"
#include "game/level_funcs.h"

union LocalColor {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

struct Units {
    BattleUnit *u[4];

    BattleUnit *At(int i)
    {
        BattleUnit **p = u;
        return p[i];
    }
};

struct Stat {
    int a, b;

    Stat() {}

    Stat(int x, int y)
    {
        a = x;
        b = y;
    }
};
struct Named;
inline int Bgr(LocalColor c)
{
    int v = (c.g << 8) | c.r;
    v |= c.a << 24;
    v |= c.b << 16;
    return v;
}

struct Named {
    char p[8];
    char name[1];
};

extern "C" {
extern int g_ResultParts[36];
extern const char *g_ResultPartNames[36];
void Layout_ReadPartPos3(Layout *, int, Pos3 *);
LocalColor Layout_GetPartColor(Layout *, int);
LocalColor Layout_GetPartColorNamed(Layout *, const char *);
extern const char s_fmt_s_s_2[1], s_fmt_s_2[1], D_089B204C[1];
void Text_Draw(
    float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_ShowPart(Layout *, int, bool);
void Layout_SetPart(Layout *, int, int);
extern int g_ResultPhase;
extern void *g_Sound;
void Layout_GetPartPos(Layout *, int, Pos2 *);
extern const Vec2 g_LayoutTextScale;
void Layout_DrawTextNamed(
    Layout *, const char *, const Vec2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned int);
void Layout_Draw(Layout *);
}

inline float Ratio(BattleHud *s)
{
    float r = 1.0f;
    if (g_Save.nextExp > 0 && s->resultState != 3 && s->resultLevel < 99) {
        int need = Level_GetNextExp(s->resultLevel);
        int left = need - g_Save.nextExp;
        r = left <= 0 ? 0.0f : (float)left / (float)need;
    }
    return r;
}

inline float R0(const BattleHud *s)
{
    if (g_Save.nextExp <= 0 || s->resultState == 3 || s->resultLevel >= 99)
        return 1.0f;
    int need = Level_GetNextExp(s->resultLevel);
    int left = need - g_Save.nextExp;
    if (left <= 0)
        return 0.0f;
    return (float)left / (float)need;
}

inline float R1(const BattleHud *s)
{
    if (g_Save.nextExp <= 0 || s->resultState == 3 || s->resultLevel >= 99)
        return 1.0f;
    int need = Level_GetNextExp(s->resultLevel);
    int left = need - g_Save.nextExp;
    return left <= 0 ? 0.0f : (float)left / (float)need;
}

inline float R2(const BattleHud *s)
{
    float r = 1.0f;
    if (g_Save.nextExp <= 0 || s->resultState == 3 || s->resultLevel >= 99)
        return r;
    int need = Level_GetNextExp(s->resultLevel);
    int left = need - g_Save.nextExp;
    r = left <= 0 ? 0.0f : (float)left / (float)need;
    return r;
}

inline float R3(const BattleHud *s)
{
    float r = 1.0f;
    if (!(g_Save.nextExp <= 0 || s->resultState == 3 || s->resultLevel >= 99)) {
        int need = Level_GetNextExp(s->resultLevel);
        int left = need - g_Save.nextExp;
        if (left <= 0)
            r = 0.0f;
        else
            r = (float)left / (float)need;
    }
    return r;
}

void BattleHud_DrawResult(BattleHud *hud)
{
    if (hud->resultState <= 0)
        return;
    FadeRect_Draw((FadeRect *)hud->resultFade);
    Pos3 p(0.0f, 0.0f, 0.0f);
    BattleHud_SetResultLevels(hud, hud->resultLevel, hud->prevLevel);
    Layout *l = &hud->resultLayout;
    Layout_ReadPartPos3(l, g_ResultParts[4], &p);
    LocalColor c = Layout_GetPartColor(l, g_ResultParts[4]);
    char name[0x100];
    sprintf(name, s_fmt_s_s_2, g_Save.familyName, ((char *)&g_Save.givenName));
    Text_Draw(p.x - 8.0f, p.y, 1.0f, 1.0f, 15, 15, name, 0, (c.a << 24) | 0xFFFFFF, 0, 0x200000, 0, 13, 0, 0);
    int r = CharaAssets_GetPlayerImage();
    if (r != -1) {
        Layout_SetPartNamed(l, g_ResultPartNames[0], r);
        if (hud->resultState == 3) {
            Layout_SetPartNamed(l, g_ResultPartNames[1], r);
            Layout_ShowPartNamed(l, g_ResultPartNames[1], true);
        } else
            Layout_ShowPartNamed(l, g_ResultPartNames[1], false);
    } else
        Layout_ShowPartNamed(l, g_ResultPartNames[1], false);
    r = CharaAssets_GetPartnerImage();
    if (r != -1) {
        Layout_SetPartNamed(l, g_ResultPartNames[2], r);
        if (hud->resultState == 3) {
            Layout_SetPartNamed(l, g_ResultPartNames[3], r);
            Layout_ShowPartNamed(l, g_ResultPartNames[3], true);
        } else
            Layout_ShowPartNamed(l, g_ResultPartNames[3], false);
    } else
        Layout_ShowPart(l, g_ResultParts[3], false);
    Layout_ReadPartPos3(l, g_ResultParts[9], &p);
    c = Layout_GetPartColor(l, g_ResultParts[9]);
    BattleHud_DrawFiveDigits(g_Save.nextExp, (int)p.x, (int)p.y, (c.a << 24) | 0xFFFFFF, 0);
    Layout_ReadPartPos3(l, g_ResultParts[10], &p);
    c = Layout_GetPartColor(l, g_ResultParts[10]);
    BattleHud_DrawFiveDigits(hud->resultExp, (int)p.x, (int)p.y, (c.a << 24) | 0xFFFFFF, 1);
    Layout_ReadPartPos3(l, g_ResultParts[7], &p);
    c = Layout_GetPartColor(l, g_ResultParts[7]);
    BattleHud_DrawSevenDigits(g_Save.money, (int)p.x, (int)p.y, (c.a << 24) | (c.b << 16) | (c.g << 8) | c.r, 0);
    Layout_ReadPartPos3(l, g_ResultParts[8], &p);
    c = Layout_GetPartColor(l, g_ResultParts[8]);
    BattleHud_DrawSevenDigits(hud->resultMoney, (int)p.x, (int)p.y, (c.a << 24) | 0xFFFFFF, 1);
    if (hud->dropCategory != -1 && hud->dropItem != -1) {
        char buf[0x100];
        int tex;
        Named *it = (Named *)Item_Find(hud->dropCategory, hud->dropItem);
        if (it) {
            tex = 0x1340006;
            sprintf(buf, s_fmt_s_2, it->name);
        } else {
            Named *e = (Named *)Equip_Find(hud->dropCategory, hud->dropItem);
            tex = 0x1340005;
            if (e)
                sprintf(buf, s_fmt_s_2, e->name);
            else
                sprintf(buf, D_089B204C);
        }
        Layout_ShowPart(l, g_ResultParts[11], true);
        Layout_ShowPart(l, 0x18, true);
        Layout_ShowPart(l, 0x19, true);
        Layout_SetPart(l, g_ResultParts[11], tex);
        Layout_ReadPartPos3(l, g_ResultParts[12], &p);
        c = Layout_GetPartColor(l, g_ResultParts[12]);
        Text_Draw(p.x, p.y + 8.0f, 1.0f, 1.0f, 15, 15, buf, 0, (c.a << 24) | 0xFFFFFF, 0, 0x200000, 0, 13, 0, 0);
        if (g_ResultPhase == 0 && c.a >= 255) {
            int pp = 1;
            Sound_PlaySeIndex((Sound *)g_Sound, 0x17, pp, 0, 0x7F, 0x40);
            g_ResultPhase = -1;
        }
    } else {
        Layout_ShowPartNamed(l, g_ResultPartNames[11], false);
        Layout_ShowPartNamed(l, g_ResultPartNames[12], false);
        Layout_ShowPartNamed(l, g_ResultPartNames[15], false);
        Layout_ShowPartNamed(l, g_ResultPartNames[16], false);
        Layout_ShowPartNamed(l, g_ResultPartNames[17], false);
    }
    if (hud->newSkill >= 0) {
        Layout_ShowPartNamed(l, g_ResultPartNames[31], true);
        Layout_ShowPartNamed(l, g_ResultPartNames[32], true);
        Layout_ShowPartNamed(l, g_ResultPartNames[33], true);
        Layout_ShowPartNamed(l, g_ResultPartNames[34], true);
        Layout_ShowPartNamed(l, g_ResultPartNames[35], true);
        const char *nm = g_ResultPartNames[31];
        if (nm) {
            int tex = Skill_GetIcon(hud->newSkill);
            Pos2 q(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)nm), &q);
            LocalColor t = Layout_GetPartColorNamed(l, nm);
            BattleHud_DrawSprite(q.x, q.y, 1.0f, 1.0f, 0.0f, t.v, 0, 0, tex, 0, 13, true, true);
        }
        nm = g_ResultPartNames[32];
        if (nm) {
            const char *t = ChaData_Text0(hud->newSkill);
            if (t) {
                Pos2 at(0.0f, g_LayoutTextScale.y * 0.5f);
                Layout_DrawTextNamed(l, nm, &g_LayoutTextScale, t, &at, 0, 3, -1, 0);
            }
        }
    } else {
        Layout_ShowPartNamed(l, g_ResultPartNames[31], false);
        Layout_ShowPartNamed(l, g_ResultPartNames[32], false);
        Layout_ShowPartNamed(l, g_ResultPartNames[33], false);
        Layout_ShowPartNamed(l, g_ResultPartNames[34], false);
        Layout_ShowPartNamed(l, g_ResultPartNames[35], false);
    }
    Layout_ShowPart(l, g_ResultParts[14], false);
    Layout_ReadPartPos3(l, g_ResultParts[14], &p);
    c = Layout_GetPartColor(l, g_ResultParts[14]);
    float rate = R1(hud) * 86.0f;
    BattleHud_DrawImageRect((c.a << 24) | 0xFFF9C0, -1, 0, 0, 13, p.x, p.y, rate, 5.0f, 0.0f, 0.0f);
    if (hud->resultPage == 1) {
        Stat st;
        st.a = 0;
        st.b = 0;
        BattleHud_SetResultLevels(hud, hud->resultLevel, hud->prevLevel);
        st.a = hud->prevMasterMaxMp;
        st.b = 0;
        {
            Battle *b = Battle_Get();
            if (b)
                st.b = Chara_GetMaxMp(((Units *)b->units)->At(2)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 0);
        st.a = hud->prevMaxHp;
        st.b = 0;
        {
            Battle *b = Battle_Get();
            if (b)
                st.b = Chara_GetMaxHp(((Units *)b->units)->At(0)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 1);
        st.a = hud->prevMaxMp;
        st.b = 0;
        {
            Battle *b = Battle_Get();
            if (b)
                st.b = Chara_GetMaxMp(((Units *)b->units)->At(0)->actor);
        }
        BattleHud_DrawResultRow(hud, (int *)&st, 2);
        st.a = hud->oldParamPoints;
        st.b = g_Save.paramPoints;
        BattleHud_DrawResultRow(hud, (int *)&st, 3);
    }
    if (hud->resultState == 4 || hud->resultState == 5) {
        Layout_ReadPartPos3(l, g_ResultParts[13], &p);
        c = Layout_GetPartColor(l, g_ResultParts[13]);
    }
    Layout_Draw(l);
}
