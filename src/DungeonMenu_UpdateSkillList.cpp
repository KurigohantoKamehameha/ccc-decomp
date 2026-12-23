extern "C" {
#include "game/pad.h"
struct Mob { int flags; void *f4; };
struct Actor { char p[0x8DC]; void *f8DC; char q[0x54]; Actor *f934; char r[0x1B84 - 0x938]; void *f1B84; int f1B88; void SetSk(void *k, int c) { f1B88 = c; f1B84 = k; } void Set(void *k) { f1B84 = k; if (f934) f934->f1B84 = k; } void SetC(int c, void *k) { f1B88 = c; f1B84 = k; if (f934) f934->f1B84 = k; } };
struct S { char p[0x48]; Mob *mob; char q[0x68]; int fB4, fB8, fBC, fC0, fC4, fC8, fCC, fD0, fD4; char r[0x10]; int fE8, fEC, fF0, fF4; };
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int); int DungeonMenu_CanUseSkill(S *, int); Actor *Actor_FindByKind(int); void *func_088286D4(Actor *, int, int); int func_088251EC(void *, Actor *, int); int func_088270A0(Actor *);
void DungeonMenu_ScrollList(S *, int); void func_088272C4(Actor *, int); short SkillData_Get18(void *); float MotionSet_GetLength(void *, int, int); void func_088178F0(Actor *, int, int); void func_08817E04(Actor *, int, int); void DungeonMenu_Close(S *);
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
                        int cost = func_088251EC(func_088286D4(a, s->fF0, 1), a, 0);
                        int have = func_088270A0(a);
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
            void *sk = func_088286D4(a, s->fF0, 1);
            int cost = func_088251EC(sk, a, 0);
            if (!(func_088270A0(a) < cost) && a)
            {
                func_088272C4(a, -cost);
                a->f1B84 = sk;
                a->f1B88 = cost;
                if (a->f934)
                    a->f934->f1B84 = sk;
                void *eff = a->f8DC;
                int n = (int)(MotionSet_GetLength(eff, -1, SkillData_Get18(sk)) * 0.5f);
                if (n == 0)
                    n = 45;
                func_088178F0(a, 11, 1);
                func_08817E04(a, n, 1);
            }
            DungeonMenu_Close(s);
        }
        break;
    }
}
}
