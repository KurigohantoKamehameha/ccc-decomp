extern "C" {
#include "game/pad.h"
#include "game/mob.h"
struct Actor { char p[0x8DC]; void *model; char q[0x54]; Actor *link; char r[0x1B84 - 0x938]; void *usedSkill; int usedSkillCost; void SetSk(void *k, int c) { usedSkillCost = c; usedSkill = k; } void Set(void *k) { usedSkill = k; if (link) link->usedSkill = k; } void SetC(int c, void *k) { usedSkillCost = c; usedSkill = k; if (link) link->usedSkill = k; } };
struct S { char p[0x48]; Mob *mob; char q[0x68]; int step, listStep, tab, helpMode, tabCursor, itemCount, visibleItems, itemRow, itemCursor; char r[0x10]; int skillCount, visibleSkills, skillRow, skillCursor; };
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int); int DungeonMenu_CanUseSkill(S *, int); Actor *Actor_FindByKind(int); void *Master_GetEquipSkill(Actor *, int, int); int Skill_GetMpCost(void *, Actor *, int); int Chara_GetMp(Actor *);
void DungeonMenu_ScrollList(S *, int); void Chara_AddMp(Actor *, int); short SkillData_Get18(void *); float MotionSet_GetLength(void *, int, int); void Actor_SetAction(Actor *, int, int); void ActorMgr_RequestHidden(Actor *, int, int); void DungeonMenu_Close(S *);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline int Max0(int v) { int r = 0; if (v >= 0) r = v; return r; }
inline void Set(Actor *a, void *sk) { a->usedSkill = sk; if (a->link) a->link->usedSkill = sk; }
inline void SetC(Actor *a, int c, void *sk) { a->usedSkillCost = c; a->usedSkill = sk; if (a->link) a->link->usedSkill = sk; }
void DungeonMenu_UpdateSkillList(S *s)
{
    switch (s->listStep)
    {
    case 10:
        {
            int count = s->skillCount;
            int ok = Hit(9);
            if (count)
            {
                int moved = 0;
                int prev = s->skillRow;
                if (ok)
                {
                    if (DungeonMenu_CanUseSkill(s, -1))
                    {
                        Actor *a = Actor_FindByKind(0);
                        int cost = Skill_GetMpCost(Master_GetEquipSkill(a, s->skillRow, 1), a, 0);
                        int have = Chara_GetMp(a);
                        if (have < cost)
                        {
                            Play(7, true);
                            break;
                        }
                        Play(3, false);
                        s->listStep = 30;
                    }
                    else
                    {
                        Play(7, true);
                    }
                }
                else
                    if (Hit(2))
                    {
                        if (--s->skillRow < 0)
                        {
                            s->skillRow = count - 1;
                            s->skillCursor = s->visibleSkills - 1;
                        }
                        else
                        {
                            s->skillCursor = Max0(--s->skillCursor);
                        }
                        moved = 1;
                    }
                    else
                        if (Hit(4))
                        {
                            if (++s->skillRow >= count)
                            {
                                s->skillRow = 0;
                                s->skillCursor = 0;
                            }
                            else
                            {
                                if (++s->skillCursor >= s->visibleSkills)
                                    s->skillCursor = s->visibleSkills - 1;
                            }
                            moved = 1;
                        }
                if (moved && prev != s->skillRow)
                {
                    Play(2, true);
                    DungeonMenu_ScrollList(s, s->skillCursor);
                }
            }
            else
                if (ok)
                {
                    Play(7, true);
                }
            break;
        }
    case 30:
        s->listStep = 31;
        break;
    case 31:
        if (s->mob->flags & 2)
        {
            Actor *a = Actor_FindByKind(0);
            void *sk = Master_GetEquipSkill(a, s->skillRow, 1);
            int cost = Skill_GetMpCost(sk, a, 0);
            if (!(Chara_GetMp(a) < cost) && a)
            {
                Chara_AddMp(a, -cost);
                a->usedSkill = sk;
                a->usedSkillCost = cost;
                if (a->link)
                    a->link->usedSkill = sk;
                void *eff = a->model;
                int n = (int)(MotionSet_GetLength(eff, -1, SkillData_Get18(sk)) * 0.5f);
                if (n == 0)
                    n = 45;
                Actor_SetAction(a, 11, 1);
                ActorMgr_RequestHidden(a, n, 1);
            }
            DungeonMenu_Close(s);
        }
        break;
    }
}
}
