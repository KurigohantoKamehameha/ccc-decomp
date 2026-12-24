extern "C" {
#include "game/pad.h"
#include "game/mob.h"
#include "game/dungeon_menu.h"
#include "game/actor_funcs.h"
#include "game/actor_actions.h"

extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int); int DungeonMenu_CanUseSkill(DungeonMenu *, int);void *Master_GetEquipSkill(Actor *, int, int); int Skill_GetMpCost(void *, Actor *, int); int Chara_GetMp(Actor *);
void DungeonMenu_ScrollList(DungeonMenu *, int); void Chara_AddMp(Actor *, int); short SkillData_Get18(void *); float MotionSet_GetLength(void *, int, int);void DungeonMenu_Close(DungeonMenu *);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline int Max0(int v) { int r = 0; if (v >= 0) r = v; return r; }
inline void Set(Actor *a, void *sk) { a->usedSkill = (int)sk; if (a->partner) a->partner->usedSkill = (int)sk; }
inline void SetC(Actor *a, int c, void *sk) { a->skillCost = c; a->usedSkill = (int)sk; if (a->partner) a->partner->usedSkill = (int)sk; }
void DungeonMenu_UpdateSkillList(DungeonMenu *s)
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
        if (((Mob *)s->mob)->flags & 2)
        {
            Actor *a = Actor_FindByKind(0);
            void *sk = Master_GetEquipSkill(a, s->skillRow, 1);
            int cost = Skill_GetMpCost(sk, a, 0);
            if (!(Chara_GetMp(a) < cost) && a)
            {
                Chara_AddMp(a, -cost);
                a->usedSkill = (int)sk;
                a->skillCost = cost;
                if (a->partner)
                    a->partner->usedSkill = (int)sk;
                void *eff = a->motionSet;
                int n = (int)(MotionSet_GetLength(eff, -1, SkillData_Get18(sk)) * 0.5f);
                if (n == 0)
                    n = 45;
                Actor_SetAction(a, ACTION_USE_SKILL, 1);
                ActorMgr_RequestHidden(a, n, 1);
            }
            DungeonMenu_Close(s);
        }
        break;
    }
}
}
