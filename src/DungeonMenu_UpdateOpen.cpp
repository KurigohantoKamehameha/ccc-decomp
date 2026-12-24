extern "C" {
#include "game/pad.h"
#include "game/mob.h"
#include "game/dungeon_menu.h"
struct S { char p[0x48]; Mob *mob; char q[0x68]; int step, listStep, tab, helpMode, tabCursor, itemCount, visibleItems, itemRow, itemCursor; char r[0x10]; int skillCount, visibleSkills, skillRow, skillCursor; char t[8]; char scrollBar[4]; };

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
    switch (s->step)
    {
    case 0:
        Play(0x21);
        Mob_Play(((Mob *)g_DungeonMenu->mob), -1, 7, 0);
        s->step = 1;
        s->skillRow = s->tabCursor = 0;
        s->skillCursor = 0;
        s->skillCount = Player_GetSkillCount();
        s->visibleSkills = 6;
        s->visibleSkills = Min(s->skillCount, 6);
        s->itemCursor = s->itemRow = 0;
        s->itemCount = Item_CountOwnedInCategory(1);
        s->visibleItems = 6;
        n = s->itemCount;
        s->visibleItems = Min(n, 6);
        float w = 126.0f, h = n * 21;
        ScrollBar_Setup(s->scrollBar, 0xFF92C928, 0xFF293E00, w, h, n);
        ScrollBar_SetLayer(s->scrollBar, 1);
        ScrollBar_SetPriority(s->scrollBar, 5);
        ScrollBar_SetAdditive(s->scrollBar);
        Shop_UpdateTabAndHelpIcons(s);
        DungeonMenu_ScrollList(s, 0);
        s->listStep = 10;
        break;
    case 1:
        if (((Mob *)s->mob)->flags & 2)
            s->step = 10;
        break;
    case 10:
        n = 0;
        if (s->listStep == 10)
        {
            if (Hit(10))
            {
                Play(5);
                Mob_Play(((Mob *)s->mob), -1, 8, 0);
                s->step = 20;
            }
            else
                if (Hit(5) || Hit(6))
                {
                    if (--s->tabCursor <= -1)
                        s->tabCursor = 1;
                    n = 1;
                }
                else
                    if (Hit(3) || Hit(7))
                    {
                        if (++s->tabCursor > 1)
                        {
                            s->tabCursor = 0;
                        }
                        n = 1;
                    }
            if (n)
            {
                switch (s->tabCursor)
                {
                case 0:
                    s->helpMode = s->tab = 1;
                    DungeonMenu_ScrollList(s, s->itemCursor);
                    break;
                case 1:
                    s->tab = 2;
                    s->helpMode = 2;
                    DungeonMenu_ScrollList(s, s->skillCursor);
                    break;
                }
                Shop_UpdateTabAndHelpIcons(s);
                Play(15);
            }
        }
        switch (s->tab)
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
