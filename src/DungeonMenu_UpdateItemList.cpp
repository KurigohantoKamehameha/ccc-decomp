extern "C" {
#include "game/pad.h"
#include "game/actor_funcs.h"
#include "game/dungeon_menu.h"
#include "game/actor_actions.h"

struct Item {
    int a, b;
};

extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
bool Pad_IsFastRepeat(Pad *, int);
int DungeonMenu_CanUseItem(DungeonMenu *);
void ScrollBar_ToEnd(void *);
void ScrollBar_ScrollUp(void *, int);
void ScrollBar_ToTop(void *);
void ScrollBar_ScrollDown(void *, int);
void DungeonMenu_ScrollList(DungeonMenu *, int);
Item *Item_GetOwnedInCategory(int, int, int *);
float MotionSet_GetLength(void *, int, int);
int Field_GetFlags(void);
void Inventory_Add(int, int, int);
void Var_CountItemUse(int);
void DungeonMenu_Close(DungeonMenu *);

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline bool Held(int i)
{
    return g_Pad.btn[i].pressed == 0 || g_Pad.btn[i].pressed == 1;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void Blink(DungeonMenu *s, int dir)
{
    if (dir < 0) {
        if (s->itemRow == s->itemCount - 1)
            ScrollBar_ToEnd(s->scrollBar);
        else
            ScrollBar_ScrollUp(s->scrollBar, 1);
    } else {
        if (s->itemRow == 0)
            ScrollBar_ToTop(s->scrollBar);
        else
            ScrollBar_ScrollDown(s->scrollBar, 1);
    }
}

void DungeonMenu_UpdateItemList(DungeonMenu *dungeonMenu)
{
    switch (dungeonMenu->listStep) {
    case 10:
        if (dungeonMenu->itemCount) {
            int dir = 0;
            int old = dungeonMenu->itemRow;
            if (!Held(2) && !Held(4))
                dungeonMenu->scrollFlags &= ~1;
            if (Hit(9)) {
                if (!DungeonMenu_CanUseItem(dungeonMenu)) {
                    Play(7, true);
                } else {
                    Play(3, false);
                    dungeonMenu->listStep = 30;
                }
            } else if (Pad_IsFastRepeat(&g_Pad, 2)) {
                int fl = dungeonMenu->scrollFlags;
                dungeonMenu->itemRow--;
                int nf = 1 | fl;
                if (dungeonMenu->itemRow <= -1) {
                    if (fl & 1) {
                        dungeonMenu->itemRow = 0;
                        dungeonMenu->itemCursor = 0;
                    } else {
                        dungeonMenu->itemRow = dungeonMenu->itemCount - 1;
                        dungeonMenu->itemCursor = dungeonMenu->visibleItems - 1;
                    }
                } else {
                    dungeonMenu->itemCursor--;
                    if (dungeonMenu->itemRow <= 0) {
                        dungeonMenu->itemRow = 0;
                        dungeonMenu->itemCursor = 0;
                    } else {
                        dungeonMenu->itemCursor = dungeonMenu->itemCursor < 1 ? 1 : dungeonMenu->itemCursor;
                    }
                }
                dungeonMenu->scrollFlags = nf;
                dir = -1;
            } else if (Pad_IsFastRepeat(&g_Pad, 4)) {
                dungeonMenu->itemRow++;
                bool ov = dungeonMenu->itemRow >= dungeonMenu->itemCount;
                int nf = dungeonMenu->scrollFlags | 1;
                if (dungeonMenu->itemRow >= dungeonMenu->itemCount) {
                    if (dungeonMenu->scrollFlags & 1) {
                        dungeonMenu->itemRow = dungeonMenu->itemCount - 1;
                        dungeonMenu->itemCursor = dungeonMenu->visibleItems - 1;
                    } else {
                        dungeonMenu->itemRow = 0;
                        dungeonMenu->itemCursor = 0;
                    }
                } else {
                    dungeonMenu->itemCursor++;
                    if (dungeonMenu->itemRow >= dungeonMenu->itemCount - 1) {
                        dungeonMenu->itemRow = dungeonMenu->itemCount - 1;
                        dungeonMenu->itemCursor = dungeonMenu->visibleItems - 1;
                    } else if (dungeonMenu->itemCursor >= dungeonMenu->visibleItems - 1) {
                        dungeonMenu->itemCursor = dungeonMenu->visibleItems - 2;
                    }
                }
                dungeonMenu->scrollFlags = nf;
                dir = 1;
            }
            if (dir && old != dungeonMenu->itemRow) {
                Blink(dungeonMenu, dir);
                Play(2, true);
                DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->itemCursor);
            }
        } else if (Hit(9)) {
            Play(7, true);
        }
        break;
    case 30:
        dungeonMenu->listStep = 31;
        break;
    case 31:
        if (*((int *)dungeonMenu->mob) & 2) {
            Item *item = Item_GetOwnedInCategory(dungeonMenu->itemRow, 1, 0);
            int ok = 1;
            if (item) {
                Actor *a = Actor_FindByKind(0);
                if (a) {
                    a->usedItemCategory = item->a;
                    a->usedItemId = item->b;
                    int v = (int)(0.5f * MotionSet_GetLength(a->motionSet, -1, 0x5DC));
                    Actor_SetAction(a, ACTION_USE_ITEM, 1);
                    if (v == 0)
                        v = 45;
                    ActorMgr_RequestHidden(a, v, 1);
                }
                if (((item->a << 16) | item->b) == 0x10003 && (Field_GetFlags() & 0x100000))
                    ok = 0;
                if (ok == 1) {
                    Inventory_Add(item->a, item->b, -1);
                    Var_CountItemUse(1);
                }
            }
            DungeonMenu_Close(dungeonMenu);
        }
        break;
    }
}
}
