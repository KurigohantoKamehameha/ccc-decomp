extern "C" {
#include "game/pad.h"
#include "game/mob.h"
#include "game/dungeon_menu.h"
struct S { char p[0x48]; Mob *mob; char q[0x68]; int fB4, fB8, fBC, fC0, fC4, fC8, fCC, fD0, fD4; char r[0x10]; int fE8, fEC, fF0, fF4; char t[8]; char f100[4]; };

extern DungeonMenu *g_DungeonMenu; extern void *g_Sound;
int Mob_Play(Mob *, int, int, int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); int Player_GetSkillCount(void); int Item_CountOwnedInCategory(int);
void ScrollBar_Setup(void *, int, int, float, float, float); void ScrollBar_SetLayer(void *, int); void ScrollBar_SetPriority(void *, int); void ScrollBar_SetAdditive(void *); void Shop_UpdateTabAndHelpIcons(S *); void DungeonMenu_ScrollList(S *, int);
void DungeonMenu_UpdateItemList(S *); void DungeonMenu_UpdateSkillList(S *); void DungeonMenu_Close(S *);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play_(int id, bool c) { Sound_PlaySeIndex(g_Sound, id, c, 0, 0x7F, 0x40); }
inline void Play(int id) { Play_(id, false); }
inline int Min(int a, int b) { if (a < b) return a; return b; }
void DungeonMenu_UpdateOpen(S *s)
{
    int n;
    switch (s->fB4)
    {
    case 0:
        Play(0x21);
        Mob_Play(((Mob *)g_DungeonMenu->mob), -1, 7, 0);
        s->fB4 = 1;
        s->fF0 = s->fC4 = 0;
        s->fF4 = 0;
        s->fE8 = Player_GetSkillCount();
        s->fEC = 6;
        s->fEC = Min(s->fE8, 6);
        s->fD4 = s->fD0 = 0;
        s->fC8 = Item_CountOwnedInCategory(1);
        s->fCC = 6;
        n = s->fC8;
        s->fCC = Min(n, 6);
        float w = 126.0f, h = n * 21;
        ScrollBar_Setup(s->f100, 0xFF92C928, 0xFF293E00, w, h, n);
        ScrollBar_SetLayer(s->f100, 1);
        ScrollBar_SetPriority(s->f100, 5);
        ScrollBar_SetAdditive(s->f100);
        Shop_UpdateTabAndHelpIcons(s);
        DungeonMenu_ScrollList(s, 0);
        s->fB8 = 10;
        break;
    case 1:
        if (((Mob *)s->mob)->flags & 2)
            s->fB4 = 10;
        break;
    case 10:
        n = 0;
        if (s->fB8 == 10)
        {
            if (Hit(10))
            {
                Play(5);
                Mob_Play(((Mob *)s->mob), -1, 8, 0);
                s->fB4 = 20;
            }
            else
                if (Hit(5) || Hit(6))
                {
                    if (--s->fC4 <= -1)
                        s->fC4 = 1;
                    n = 1;
                }
                else
                    if (Hit(3) || Hit(7))
                    {
                        if (++s->fC4 > 1)
                        {
                            s->fC4 = 0;
                        }
                        n = 1;
                    }
            if (n)
            {
                switch (s->fC4)
                {
                case 0:
                    s->fC0 = s->fBC = 1;
                    DungeonMenu_ScrollList(s, s->fD4);
                    break;
                case 1:
                    s->fBC = 2;
                    s->fC0 = 2;
                    DungeonMenu_ScrollList(s, s->fF4);
                    break;
                }
                Shop_UpdateTabAndHelpIcons(s);
                Play(15);
            }
        }
        switch (s->fBC)
        {
        case 1:
            DungeonMenu_UpdateItemList(s);
            break;
        case 2:
            DungeonMenu_UpdateSkillList(s);
            break;
        }
        break;
    case 20:
        if (((Mob *)s->mob)->flags & 2)
            DungeonMenu_Close(s);
        break;
    }
}
}
