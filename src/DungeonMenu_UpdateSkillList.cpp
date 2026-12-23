extern "C" {
#include "game/pad.h"
#include "game/mob.h"
struct Actor { char p[0x8DC]; void *f8DC; char q[0x54]; Actor *f934; char r[0x1B84 - 0x938]; void *f1B84; int f1B88; void SetSk(void *k, int c) { f1B88 = c; f1B84 = k; } void Set(void *k) { f1B84 = k; if (f934) f934->f1B84 = k; } void SetC(int c, void *k) { f1B88 = c; f1B84 = k; if (f934) f934->f1B84 = k; } };
struct S { char p[0x48]; Mob *mob; char q[0x68]; int fB4, fB8, fBC, fC0, fC4, fC8, fCC, fD0, fD4; char r[0x10]; int fE8, fEC, fF0, fF4; };
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int); int DungeonMenu_CanUseSkill(S *, int); Actor *Actor_FindByKind(int); void *Master_GetEquipSkill(Actor *, int, int); int Skill_GetMpCost(void *, Actor *, int); int Chara_GetMp(Actor *);
void DungeonMenu_ScrollList(S *, int); void Chara_AddMp(Actor *, int); short SkillData_Get18(void *); float MotionSet_GetLength(void *, int, int); void Actor_SetAction(Actor *, int, int); void ActorMgr_RequestHidden(Actor *, int, int); void DungeonMenu_Close(S *);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline int Max0(int v) { int r = 0; if (v >= 0) r = v; return r; }
inline void Set(Actor *a, void *sk) { a->f1B84 = sk; if (a->f934) a->f934->f1B84 = sk; }
inline void SetC(Actor *a, int c, void *sk) { a->f1B88 = c; a->f1B84 = sk; if (a->f934) a->f934->f1B84 = sk; }
void DungeonMenu_UpdateSkillList(S *s)
{
    switch (s->fB8)
    {
    case 10:
        {
            int count = s->fE8;
            int ok = Hit(9);
            if (count)
            {
                int moved = 0;
                int prev = s->fF0;
                if (ok)
                {
                    if (DungeonMenu_CanUseSkill(s, -1))
                    {
                        Actor *a = Actor_FindByKind(0);
                        int cost = Skill_GetMpCost(Master_GetEquipSkill(a, s->fF0, 1), a, 0);
                        int have = Chara_GetMp(a);
                        if (have < cost)
                        {
                            Play(7, true);
                            break;
                        }
                        Play(3, false);
                        s->fB8 = 30;
                    }
                    else
                    {
                        Play(7, true);
                    }
                }
                else
                    if (Hit(2))
                    {
                        if (--s->fF0 < 0)
                        {
                            s->fF0 = count - 1;
                            s->fF4 = s->fEC - 1;
                        }
                        else
                        {
                            s->fF4 = Max0(--s->fF4);
                        }
                        moved = 1;
                    }
                    else
                        if (Hit(4))
                        {
                            if (++s->fF0 >= count)
                            {
                                s->fF0 = 0;
                                s->fF4 = 0;
                            }
                            else
                            {
                                if (++s->fF4 >= s->fEC)
                                    s->fF4 = s->fEC - 1;
                            }
                            moved = 1;
                        }
                if (moved && prev != s->fF0)
                {
                    Play(2, true);
                    DungeonMenu_ScrollList(s, s->fF4);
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
        s->fB8 = 31;
        break;
    case 31:
        if (s->mob->flags & 2)
        {
            Actor *a = Actor_FindByKind(0);
            void *sk = Master_GetEquipSkill(a, s->fF0, 1);
            int cost = Skill_GetMpCost(sk, a, 0);
            if (!(Chara_GetMp(a) < cost) && a)
            {
                Chara_AddMp(a, -cost);
                a->f1B84 = sk;
                a->f1B88 = cost;
                if (a->f934)
                    a->f934->f1B84 = sk;
                void *eff = a->f8DC;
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
