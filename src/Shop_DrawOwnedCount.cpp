#include "game/layout.h"

union Color { int word; unsigned char rgba[4]; };
extern "C" {
struct __attribute__((aligned(16))) Pos { float x, y; int z, w; Pos() {} Pos(float a, float b) { x = a; y = b; } };
struct St { int mode; int a[3]; int row, top; };
struct Item { int id, kind; };
struct S { char p[0x2A0]; Layout lay; char pad300[0x9B0]; char seq[0x14]; St st; };
extern const char D_089BA3A0[1], D_089BA3A8[1];
extern const char *D_08A28FD8;
extern const float D_08B654F0;
extern const float D_089B85D8, D_089B85DC;
extern const int D_089BA4B8[10];
int Shop_IsState(void *, const char *);
Item *Shop_GetItemAt(S *, int);
Item *Shop_GetEquipAt(S *, int);
void Item_FindOwned(int, int, Item **, int *);
void Equip_FindOwned(int, int, Item **, int *);
void Item_GetOwned(int, Item **, int *);
void Equip_GetOwned(int, Item **, int *);
void *Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, void *, Pos *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Number_DrawEx(const int *, const Pos *, const Pos *, int, int, int, int, int, int, unsigned char, int);
inline Pos Size() { Pos r(D_089B85D8, D_089B85DC); return r; }
void Shop_DrawOwnedCount(S *s)
{
    Pos size;
    St *st = &s->st;
    int idx = st->row + st->top;
    int number = 0;
    int a = Shop_IsState(s->seq, D_089BA3A0);
    int b = Shop_IsState(s->seq, D_089BA3A8);
    if (st->mode == 0) {
        if (a) {
            Item *it = Shop_GetItemAt(s, idx);
            int id = -1, kind = -1;
            if (it) {
                id = it->id;
                kind = it->kind;
            }
            Item_FindOwned(id, kind, &it, &number);
        } else if (b) {
            Item *it = Shop_GetEquipAt(s, idx);
            int id = -1, kind = -1;
            if (it) {
                id = it->id;
                kind = it->kind;
            }
            Equip_FindOwned(id, kind, &it, &number);
        }
    } else if (st->mode == 1) {
        if (a) {
            Item *it = 0;
            Item_GetOwned(idx, &it, &number);
        } else if (b) {
            Item *it = 0;
            Equip_GetOwned(idx, &it, &number);
        }
    }
    Layout *lay = &s->lay;
    Pos pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, Layout_FindPart(lay, D_08A28FD8), &pos);
    pos.x += D_08B654F0;
    pos.x += 3.0f;
    pos.y -= 2.0f;
    Color c = Layout_GetPartColorNamed(lay, D_08A28FD8);
    Number_DrawEx(D_089BA4B8, &(size = Size()), &pos, number, 1, 1, c.word, 1, 15, 0, 0);
}
}
