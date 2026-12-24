extern "C" {
#include "game/pad.h"
#include "game/mob.h"
#include "game/dungeon_menu.h"
#include "game/actor_funcs.h"
#include "game/actor_actions.h"

extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
int DungeonMenu_CanUseSkill(DungeonMenu *, int);
void *Master_GetEquipSkill(Actor *, int, int);
int Skill_GetMpCost(void *, Actor *, int);
int Chara_GetMp(Actor *);
void DungeonMenu_ScrollList(DungeonMenu *, int);
void Chara_AddMp(Actor *, int);
short SkillData_Get18(void *);
float MotionSet_GetLength(void *, int, int);
void DungeonMenu_Close(DungeonMenu *);

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline int Max0(int v)
{
    int r = 0;
    if (v >= 0)
        r = v;
    return r;
}

inline void Set(Actor *a, void *sk)
{
    a->usedSkill = (int)sk;
    if (a->partner)
        a->partner->usedSkill = (int)sk;
}

inline void SetC(Actor *a, int c, void *sk)
{
    a->skillCost = c;
    a->usedSkill = (int)sk;
    if (a->partner)
        a->partner->usedSkill = (int)sk;
}

void DungeonMenu_UpdateSkillList(DungeonMenu *dungeonMenu)
{
    switch (dungeonMenu->listStep) {
    case 10: {
        int count = dungeonMenu->skillCount;
        int ok = Hit(9);
        if (count) {
            int moved = 0;
            int prev = dungeonMenu->skillRow;
            if (ok) {
                if (DungeonMenu_CanUseSkill(dungeonMenu, -1)) {
                    Actor *a = Actor_FindByKind(0);
                    int cost = Skill_GetMpCost(Master_GetEquipSkill(a, dungeonMenu->skillRow, 1), a, 0);
                    int have = Chara_GetMp(a);
                    if (have < cost) {
                        Play(7, true);
                        break;
                    }
                    Play(3, false);
                    dungeonMenu->listStep = 30;
                } else {
                    Play(7, true);
                }
            } else if (Hit(2)) {
                if (--dungeonMenu->skillRow < 0) {
                    dungeonMenu->skillRow = count - 1;
                    dungeonMenu->skillCursor = dungeonMenu->visibleSkills - 1;
                } else {
                    dungeonMenu->skillCursor = Max0(--dungeonMenu->skillCursor);
                }
                moved = 1;
            } else if (Hit(4)) {
                if (++dungeonMenu->skillRow >= count) {
                    dungeonMenu->skillRow = 0;
                    dungeonMenu->skillCursor = 0;
                } else {
                    if (++dungeonMenu->skillCursor >= dungeonMenu->visibleSkills)
                        dungeonMenu->skillCursor = dungeonMenu->visibleSkills - 1;
                }
                moved = 1;
            }
            if (moved && prev != dungeonMenu->skillRow) {
                Play(2, true);
                DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->skillCursor);
            }
        } else if (ok) {
            Play(7, true);
        }
        break;
    }
    case 30:
        dungeonMenu->listStep = 31;
        break;
    case 31:
        if (((Mob *)dungeonMenu->mob)->flags & 2) {
            Actor *a = Actor_FindByKind(0);
            void *sk = Master_GetEquipSkill(a, dungeonMenu->skillRow, 1);
            int cost = Skill_GetMpCost(sk, a, 0);
            if (!(Chara_GetMp(a) < cost) && a) {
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
            DungeonMenu_Close(dungeonMenu);
        }
        break;
    }
}
}
