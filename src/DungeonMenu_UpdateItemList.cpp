extern "C" {
#include "game/pad.h"
struct Item { int a, b; };
struct Actor { char p[0x8DC]; void *f8DC; char q[0x1294]; int f1B74, f1B78; };
struct S { char p[0x48]; int *mob; char q[0x64]; int fB0, fB4, fB8; char r[0xC]; int fC8, fCC, fD0, fD4; char t[0x28]; char f100[4]; };
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int); bool Pad_IsFastRepeat(Pad *, int); int DungeonMenu_CanUseItem(S *); void ScrollBar_ToEnd(void *); void ScrollBar_ScrollUp(void *, int); void ScrollBar_ToTop(void *); void ScrollBar_ScrollDown(void *, int); void DungeonMenu_ScrollList(S *, int);
Item *Item_GetOwnedInCategory(int, int, int *); Actor *Actor_FindByKind(int); float MotionSet_GetLength(void *, int, int); int Actor_SetAction(Actor *, int, int); void ActorMgr_RequestHidden(Actor *, int, int); int Field_GetFlags(void); void Inventory_Add(int, int, int); void Var_CountItemUse(int); void DungeonMenu_Close(S *);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline bool Held(int i) { return g_Pad.btn[i].pressed == 0 || g_Pad.btn[i].pressed == 1; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline void Blink(S *s, int dir)
{
if (dir < 0) {
if (s->fD0 == s->fC8 - 1) ScrollBar_ToEnd(s->f100);
else ScrollBar_ScrollUp(s->f100, 1);
} else {
if (s->fD0 == 0) ScrollBar_ToTop(s->f100);
else ScrollBar_ScrollDown(s->f100, 1);
}
}
void DungeonMenu_UpdateItemList(S *s)
{
    switch (s->fB8) {
    case 10:
        if (s->fC8) {
            int dir = 0;
            int old = s->fD0;
            if (!Held(2) && !Held(4))
                s->fB0 &= ~1;
            if (Hit(9)) {
                if (!DungeonMenu_CanUseItem(s)) {
                    Play(7, true);
                } else {
                    Play(3, false);
                    s->fB8 = 30;
                }
            } else if (Pad_IsFastRepeat(&g_Pad, 2)) {
                int fl = s->fB0;
                s->fD0--;
                int nf = 1 | fl;
                if (s->fD0 <= -1) {
                    if (fl & 1) {
                        s->fD0 = 0;
                        s->fD4 = 0;
                    } else {
                        s->fD0 = s->fC8 - 1;
                        s->fD4 = s->fCC - 1;
                    }
                } else {
                    s->fD4--;
                    if (s->fD0 <= 0) {
                        s->fD0 = 0;
                        s->fD4 = 0;
                    } else {
                        s->fD4 = s->fD4 < 1 ? 1 : s->fD4;
                    }
                }
                s->fB0 = nf;
                dir = -1;
            } else if (Pad_IsFastRepeat(&g_Pad, 4)) {
                s->fD0++;
                bool ov = s->fD0 >= s->fC8;
                int nf = s->fB0 | 1;
                if (s->fD0 >= s->fC8) {
                    if (s->fB0 & 1) {
                        s->fD0 = s->fC8 - 1;
                        s->fD4 = s->fCC - 1;
                    } else {
                        s->fD0 = 0;
                        s->fD4 = 0;
                    }
                } else {
                    s->fD4++;
                    if (s->fD0 >= s->fC8 - 1) {
                        s->fD0 = s->fC8 - 1;
                        s->fD4 = s->fCC - 1;
                    } else if (s->fD4 >= s->fCC - 1) {
                        s->fD4 = s->fCC - 2;
                    }
                }
                s->fB0 = nf;
                dir = 1;
            }
            if (dir && old != s->fD0) {
                Blink(s, dir);
                Play(2, true);
                DungeonMenu_ScrollList(s, s->fD4);
            }
        } else if (Hit(9)) {
            Play(7, true);
        }
        break;
    case 30:
        s->fB8 = 31;
        break;
    case 31:
        if (*s->mob & 2) {
            Item *item = Item_GetOwnedInCategory(s->fD0, 1, 0);
            int ok = 1;
            if (item) {
                Actor *a = Actor_FindByKind(0);
                if (a) {
                    a->f1B74 = item->a;
                    a->f1B78 = item->b;
                    int v = (int)(0.5f * MotionSet_GetLength(a->f8DC, -1, 0x5DC));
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
