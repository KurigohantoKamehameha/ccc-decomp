extern "C" {
#include "game/pad.h"
#include "game/actor.h"
struct Item { int a, b; };

struct S { char p[0x48]; int *mob; char q[0x64]; int scrollFlags, step, listStep; char r[0xC]; int itemCount, visibleItems, itemRow, itemCursor; char t[0x28]; char scrollBar[4]; };
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int); bool Pad_IsFastRepeat(Pad *, int); int DungeonMenu_CanUseItem(S *); void ScrollBar_ToEnd(void *); void ScrollBar_ScrollUp(void *, int); void ScrollBar_ToTop(void *); void ScrollBar_ScrollDown(void *, int); void DungeonMenu_ScrollList(S *, int);
Item *Item_GetOwnedInCategory(int, int, int *); Actor *Actor_FindByKind(int); float MotionSet_GetLength(void *, int, int); int Actor_SetAction(Actor *, int, int); void ActorMgr_RequestHidden(Actor *, int, int); int Field_GetFlags(void); void Inventory_Add(int, int, int); void Var_CountItemUse(int); void DungeonMenu_Close(S *);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline bool Held(int i) { return g_Pad.btn[i].pressed == 0 || g_Pad.btn[i].pressed == 1; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline void Blink(S *s, int dir)
{
if (dir < 0) {
if (s->itemRow == s->itemCount - 1) ScrollBar_ToEnd(s->scrollBar);
else ScrollBar_ScrollUp(s->scrollBar, 1);
} else {
if (s->itemRow == 0) ScrollBar_ToTop(s->scrollBar);
else ScrollBar_ScrollDown(s->scrollBar, 1);
}
}
void DungeonMenu_UpdateItemList(S *s)
{
    switch (s->listStep) {
    case 10:
        if (s->itemCount) {
            int dir = 0;
            int old = s->itemRow;
            if (!Held(2) && !Held(4))
                s->scrollFlags &= ~1;
            if (Hit(9)) {
                if (!DungeonMenu_CanUseItem(s)) {
                    Play(7, true);
                } else {
                    Play(3, false);
                    s->listStep = 30;
                }
            } else if (Pad_IsFastRepeat(&g_Pad, 2)) {
                int fl = s->scrollFlags;
                s->itemRow--;
                int nf = 1 | fl;
                if (s->itemRow <= -1) {
                    if (fl & 1) {
                        s->itemRow = 0;
                        s->itemCursor = 0;
                    } else {
                        s->itemRow = s->itemCount - 1;
                        s->itemCursor = s->visibleItems - 1;
                    }
                } else {
                    s->itemCursor--;
                    if (s->itemRow <= 0) {
                        s->itemRow = 0;
                        s->itemCursor = 0;
                    } else {
                        s->itemCursor = s->itemCursor < 1 ? 1 : s->itemCursor;
                    }
                }
                s->scrollFlags = nf;
                dir = -1;
            } else if (Pad_IsFastRepeat(&g_Pad, 4)) {
                s->itemRow++;
                bool ov = s->itemRow >= s->itemCount;
                int nf = s->scrollFlags | 1;
                if (s->itemRow >= s->itemCount) {
                    if (s->scrollFlags & 1) {
                        s->itemRow = s->itemCount - 1;
                        s->itemCursor = s->visibleItems - 1;
                    } else {
                        s->itemRow = 0;
                        s->itemCursor = 0;
                    }
                } else {
                    s->itemCursor++;
                    if (s->itemRow >= s->itemCount - 1) {
                        s->itemRow = s->itemCount - 1;
                        s->itemCursor = s->visibleItems - 1;
                    } else if (s->itemCursor >= s->visibleItems - 1) {
                        s->itemCursor = s->visibleItems - 2;
                    }
                }
                s->scrollFlags = nf;
                dir = 1;
            }
            if (dir && old != s->itemRow) {
                Blink(s, dir);
                Play(2, true);
                DungeonMenu_ScrollList(s, s->itemCursor);
            }
        } else if (Hit(9)) {
            Play(7, true);
        }
        break;
    case 30:
        s->listStep = 31;
        break;
    case 31:
        if (*s->mob & 2) {
            Item *item = Item_GetOwnedInCategory(s->itemRow, 1, 0);
            int ok = 1;
            if (item) {
                Actor *a = Actor_FindByKind(0);
                if (a) {
                    a->usedItemCategory = item->a;
                    a->usedItemId = item->b;
                    int v = (int)(0.5f * MotionSet_GetLength(a->motionSet, -1, 0x5DC));
                    Actor_SetAction(a, 10, 1);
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
            DungeonMenu_Close(s);
        }
        break;
    }
}
}
