#include "game/battle.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/item_param.h"
struct Color4 { unsigned char a, b, c, d; };
struct BarData { int a, b, c, d; float e, f, g, h, i, j; int k, l, m, n, o; union { int p; Color4 q; }; };
extern "C" void ScrollBarState_Dtor(void *, int);
extern "C" void ScrollBarState_Assign(BarData *, const BarData *);

struct S { char p0[0x60]; Layout l60; char pC0[0x734]; int supportKind, supportCursor[3], supportRow[3], supportSkillSlot; char p814[0x10C]; Layout l920; BarData bar; char p9C0[0x50]; BarData bars[3]; };


extern "C" void BattleHud_OpenCmdPanel(BattleHud *, int, int, int, int);
struct BattleView : Battle {
    void Act(int t, int a, int b, int c) { int k = actionIdx; side[0].supportKind = t; side[0].supportCategory = a; side[0].supportItem = b; side[0].supportSkill = c; side[0].supportAction = k; }
    void Add(int v) { side[0].mpUsed += v; }
    void SetF(int i, bool v) { side[0].freeCmds[i] = v; }
    void SetG(unsigned int i, bool v) { side[0].freeCmds[i] = v; }
    void Push(int kind, bool over) { ((unsigned char *)this)[actionIdx + 0x146] = over; side[0].cmd[actionIdx] = kind; if (++actionIdx >= 6) { actionIdx = 6; side[0].pickedCmd = 0; BattleHud_OpenCmdPanel(hud, 2, 1, 0, 1); } }
};
struct Btn { int state, pressed; };
struct Pad { char p0[0x10]; Btn btn[16]; };
extern "C" {
extern void *g_Sound; extern Pad g_Pad; extern float g_HudMpDrain;
extern unsigned char g_BattleHelpVisible; struct G1 { unsigned char on; void Set() { on = 1; } void SetB(bool b) { on = b; } }; extern G1 g_SupportOpenHeld;
extern const char s_btl_spt_00[1], s_btl_spt_01[1];
 int Layout_IsMotionStop(Layout *); void Layout_PlayMotion(Layout *, int, int, int); void Pad_Clear(Pad *); void Sound_PlaySeIndex(void *, int, bool, bool, int, int);
void Layout_SetPartOffset(Layout *, int, Vec2A *); int BattleHud_CountSupport(int); void ScrollBar_SetupEx(BarData *, float, float, int, int, float, int, int); void ScrollBarState_Copy(BarData *, const BarData *);
int Chara_GetSkill(int, int, int, int); int Skill_GetMpCost(int, int, bool); short SkillData_Get04(int); int Battle_CanUseHougu(int); int Battle_GetCmdMpCost(BattleView *, int, int); int BattleCmd_IsHougu(int); int BattleUnit_Mp(int); int BattleCmd_FromSkillSlot(int); void BattleHud_OpenCmdPanel(BattleHud *, int, int, int, int);
int Master_GetEquipSkill(int, int, int); int Skill_TryPayMp(int, int, bool); int Skill_IsBlocked(int); int Flag_Get(int); ItemParam *Item_GetOwnedInCategory(int, int, int *); void BattleHud_UpdateListCursor(int, int *, int *); int Battle_CountUnitSkills(int);
void ScrollBar_ToEnd(BarData *); void ScrollBar_ScrollDown(BarData *, int); void ScrollBar_ToTop(BarData *); void ScrollBar_ScrollUp(BarData *, int); void BattleHud_OpenSupport(S *, bool); int Layout_SetPartNamed(Layout *, const char *, int); void Layout_Update(Layout *); void MenuIndicator_Update(Layout *); void ScrollBar_Update(BarData *);
}
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline BattleUnit *At(BattleUnit **p, int i) { return p[i]; }
inline int AtI(int *p, int i) { return p[i]; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" void BattleHud_UpdateSupport(S *s)
{
    g_HudMpDrain = 0.0f;
    int n = s->supportKind;
    if (s->l60.motion == 6)
    {
        if (Layout_IsMotionStop(&s->l60))
        {
            if (Hit(9))
            {
                Layout_PlayMotion(&s->l60, 7, 1, 0);
                Pad_Clear(&g_Pad);
                Play(5, true);
            }
            else
                if (Hit(5) || Hit(6) || Hit(4) || Hit(2))
                {
                    BarData *old = &s->bars[n];
                    if (Hit(5) || Hit(4))
                    {
                        if (--s->supportKind < 0)
                            s->supportKind = 2;
                    }
                    else
                        if (Hit(6) || Hit(2))
                        {
                            if (++s->supportKind >= 3)
                                s->supportKind = 0;
                        }
                    g_BattleHelpVisible = 0;
                    Play(15, false);
                    Vec2A p;
                    p.x = 0.0f;
                    p.y = s->supportRow[s->supportKind] * 21;
                    Layout_SetPartOffset(&s->l60, 2, &p);
                    if (!s->bars[s->supportKind].q.b)
                    {
                        BarData t, r;
                        ScrollBarState_Assign(&r, &s->bar);
                        t = r;
                        *old = t;
                        ScrollBarState_Dtor(&t, 2);
                        int c = BattleHud_CountSupport(s->supportKind);
                        ScrollBar_SetupEx(&s->bar, 126.0f, c * 21, 0xFF92C928, 0xFF293E00, c, 0, 14);
                    }
                    else
                    {
                        BarData t, r;
                        ScrollBarState_Assign(&r, &s->bar);
                        t = r;
                        *old = t;
                        ScrollBarState_Dtor(&t, 2);
                        ScrollBarState_Copy(&s->bar, &s->bars[s->supportKind]);
                    }
                }
                else
                    if (Hit(8))
                    {
                        bool err = false, ok = false;
                        if (BattleHud_CountSupport(s->supportKind) > 0)
                        {
                            bool done = false;
                            if (s->supportKind == 0)
                            {
                                BattleView *b = ((BattleView *)Battle_Get());
                                if (b)
                                {
                                    BattleUnit *u = At(b->units, 0);
                                    int id = Chara_GetSkill((int)u->actor, s->supportSkillSlot, 1, 0);
                                    if (s->supportCursor[s->supportKind] != -1 && id != -1)
                                    {
                                        bool over = false;
                                        int cost = Skill_GetMpCost(id, (int)u->actor, false);
                                        int can = 1;
                                        if (SkillData_Get04(id) == 3)
                                            can = Battle_CanUseHougu(0);
                                        if (can)
                                        {
                                            b->Add(-Battle_GetCmdMpCost(b, 0, b->actionIdx));
                                            if (BattleCmd_IsHougu(AtI(b->side[0].cmd, b->actionIdx)) && b->side[0].houguCount > 0)
                                                b->side[0].houguCount--;
                                        }
                                        if (BattleUnit_Mp(0) - cost < 0)
                                        {
                                            cost = 0;
                                            over = true;
                                        }
                                        if (can)
                                        {
                                            int kind = 0x20;
                                            if (SkillData_Get04(id) != 3)
                                                kind = BattleCmd_FromSkillSlot(s->supportSkillSlot);
                                            b->Push(kind, over);
                                            done = true;
                                            b->Add(cost);
                                            g_SupportOpenHeld.on = 1;
                                            ok = true;
                                            if (SkillData_Get04(id) == 3)
                                                b->side[0].houguCount++;
                                        }
                                        else
                                        {
                                            err = true;
                                        }
                                    }
                                }
                            }
                            else
                                if (s->supportKind == 1)
                                {
                                    BattleView *b = ((BattleView *)Battle_Get());
                                    if (b)
                                    {
                                        BattleUnit *u = At(b->units, 2);
                                        if (u)
                                        {
                                            int id = Master_GetEquipSkill((int)u->actor, s->supportCursor[s->supportKind], 0);
                                            if (id != -1 && Skill_TryPayMp(id, (int)u->actor, false) && !Skill_IsBlocked(id))
                                            {
                                                b->Act(1, -1, -1, id);
                                                done = true;
                                                ok = true;
                                            }
                                            else
                                            {
                                                err = true;
                                            }
                                        }
                                    }
                                }
                                else
                                    if (s->supportKind == 2)
                                    {
                                        if (Flag_Get(0x42))
                                        {
                                            err = true;
                                        }
                                        else
                                        {
                                            ItemParam *it = Item_GetOwnedInCategory(s->supportCursor[s->supportKind], 0, 0);
                                            if (it)
                                            {
                                                BattleView *b = ((BattleView *)Battle_Get());
                                                if (b)
                                                    b->Act(0, it->category, it->id, -1);
                                                done = true;
                                                ok = true;
                                            }
                                        }
                                    }
                            if (done)
                            {
                                Layout_PlayMotion(&s->l60, 7, 1, 0);
                                Pad_Clear(&g_Pad);
                            }
                        }
                        else
                        {
                            err = true;
                        }
                        if (ok)
                            Play(3, true);
                        else
                            if (err)
                                Play(7, true);
                    }
                    else
                    {
                        int old = s->supportCursor[s->supportKind];
                        BattleHud_UpdateListCursor(s->supportKind, &s->supportCursor[s->supportKind], &s->supportRow[s->supportKind]);
                        if (s->supportKind == 0)
                        {
                            int rows = Clamp(Battle_CountUnitSkills(0), 0, 6);
                            unsigned int bj = 0;
                            BattleUnit *u = 0;
                            BattleView *b = ((BattleView *)Battle_Get());
                            if (b)
                                u = At(b->units, 0);
                            const int act = u ? (int)u->actor : 0;
                            for (int i = 0; i < rows; bj++)
                            {
                                int top = s->supportCursor[s->supportKind] - s->supportRow[s->supportKind];
                                int id = -1;
                                if (act)
                                    id = Chara_GetSkill(act, top + bj, 1, 0);
                                if (id != -1)
                                {
                                    if (s->supportRow[s->supportKind] == i)
                                    {
                                        s->supportSkillSlot = top + bj;
                                        break;
                                    }
                                    i += 1;
                                }
                            }
                        }
                        int last = BattleHud_CountSupport(s->supportKind) - 1;
                        int cur = s->supportCursor[s->supportKind];
                        if (cur != old)
                        {
                            if (old < cur)
                            {
                                if (cur == last)
                                    ScrollBar_ToEnd(&s->bar);
                                else
                                    ScrollBar_ScrollDown(&s->bar, 1);
                            }
                            else
                                if (cur == 0)
                                    ScrollBar_ToTop(&s->bar);
                                else
                                    ScrollBar_ScrollUp(&s->bar, 1);
                        }
                    }
        }
    }
    else
        if (s->l60.motion == 7)
        {
            if (Layout_IsMotionStop(&s->l60))
            {
                BattleHud_OpenSupport(s, false);
                for (int i = 0; i < 3; i++)
                    s->bars[i].q.b = 0;
            }
        }
    if (BattleHud_CountSupport(s->supportKind) > 0)
    {
        Vec2A p;
        p.x = 0.0f;
        p.y = s->supportRow[s->supportKind] * 21;
        Layout_SetPartOffset(&s->l60, 2, &p);
    }
    int ia = 0x1F40072;
    int ib = 0x1F400BA;
    if (s->supportKind == 0)
    {
        ia = 0x1F40070;
        ib = 0x1F400B8;
    }
    else
        if (s->supportKind == 1)
        {
            ia = 0x1F40071;
            ib = 0x1F400B9;
        }
    Layout_SetPartNamed(&s->l60, s_btl_spt_00, ia);
    Layout_SetPartNamed(&s->l60, s_btl_spt_01, ib);
    Layout_Update(&s->l60);
    MenuIndicator_Update(&s->l920);
    ScrollBar_Update(&s->bar);
}
