#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
struct __attribute__((aligned(16))) V3 { float x, y, z; V3() { x = 0.0f; y = 0.0f; z = 0.0f; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { V pos; char p[0x10]; int color; char q[0x10]; int f34; char r[0x18]; };
struct Item { int a, b; char name[0x48]; int f50, f54, f58, f5C, f60; };
struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char name[0x30]; unsigned char a, b, c, d, e; };
struct S { char p[0x2A0]; char lay[0x1F0]; Surf a490[7], a6C0[7], a8F0[7]; char q[0x190]; char seq[0x14]; Req req; char r[0xB2]; unsigned char fDD6, fDD7; };
extern const char D_089BA3A8[1], D_089A7898[1]; extern const char *D_08A29050, *D_08A29054, *D_08A2905C, *D_08A29060, *D_08A29058, *D_08A29068, *D_08A2906C, *D_08A29064; extern V g_LayoutTextScale; extern float D_08B654F0; extern const float D_089B85D8, D_089B85DC; extern int D_089BA4B8[1], D_089BB8A4; extern unsigned int D_089BB8D0;
bool Shop_IsState(void *, const char *); int Layout_FindPart(void *, const char *); void Layout_GetPartPos(void *, int, V *); Color Layout_GetPartColorNamed(void *, const char *); void Layout_GetPartOffset3Named(void *, const char *, V3 *); int Shop_CountOwnedEquips(S *); int Equip_CountOwnedAll(void); void Layout_DrawText(void *, V *, V *, const char *, int, int, int); Item *Shop_GetEquipAt(S *, int); int Equip_GetOwned(int, Item **, int *); int Shop_CanBuyEquip(Item *, int, int); int Shop_CanSellEquip(Item *); int Shop_IsItemEntryKind2(S *, Item *); int Item_GetIconImage(int, int); void Surface_SetResource(Surf *, int); V func_089986A8(const V *, const V *); void Number_DrawEx(int *, V *, V *, int, int, int, int, int, int, bool, int);
}
inline void Col(Surf *p, int c) { p->color = c; }
inline void Pos(Surf *p, const V &v) { p->pos = v; }
inline void Off(Surf *p) { p->f34 &= ~D_089BB8A4; }
inline V DigitSize() { V r(D_089B85D8, D_089B85DC); return r; }
inline V Add(const V &a, const V &b) { V r = func_089986A8(&a, &b); return r; }
inline void Rgb2(Color &c, int r, int g, int b) { c.rgba[0] = r; c.rgba[1] = g; c.rgba[2] = b; }
inline void Rgbu(Color &c, unsigned int v) { Rgb2(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF); }
inline void Sub(V &d, float x, float y) { d.x -= x; d.y -= y; }
inline void Sub(V &d, const V &o) { d.x -= o.x; d.y -= o.y; }
extern "C" void Shop_DrawEquipList(S *s)
{
    if (!Shop_IsState(s->seq, D_089BA3A8))
        return;
    if (!s->fDD7)
        return;
    V cur(0.0f, 0.0f);
    Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A29050), &cur);
    V ic(0.0f, 0.0f);
    Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A29054), &ic);
    Req *q = &s->req;
    if (q->v0 == 0) {
        V step(-8.0f, 0.0f);
        V num(0.0f, 0.0f);
        Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A2905C), &num);
        num.x -= D_08B654F0 * 7.0f + D_08B654F0;
        num.x -= 2.0f;
        num.y -= 2.0f;
        Color cn = Layout_GetPartColorNamed(s->lay, D_08A2905C);
        V fr(0.0f, 0.0f);
        Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A29060), &fr);
        V3 z;
        Layout_GetPartOffset3Named(s->lay, D_08A29060, &z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Shop_CountOwnedEquips(s);
        if (n >= 8)
            n = 7;
        if (n <= 0) {
            V e(0.0f, 0.0f);
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A29058), &e);
            Color ec = Layout_GetPartColorNamed(s->lay, D_08A29058);
            Layout_DrawText(s->lay, &e, &g_LayoutTextScale, D_089A7898, ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                Item *it = Shop_GetEquipAt(s, q->v4 + i);
                if (it) {
                    V to;
                    V size;
                    V tp(0.0f, 0.0f);
                    Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A29058), &tp);
                    Color c = Layout_GetPartColorNamed(s->lay, D_08A29058);
                    Color c2 = cn;
                    if (!Shop_CanBuyEquip(it, q->v6, 0)) {
                        unsigned int k = D_089BB8D0;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&s->a490[i], c2.word);
                        Col(&s->a6C0[i], c.word);
                        Col(&s->a8F0[i], c.word);
                    } else {
                        Col(&s->a6C0[i], c.word);
                        Col(&s->a8F0[i], c.word);
                        if (i == q->v5) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&s->a490[i], c2.word);
                    }
                    Pos(&s->a490[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&s->a6C0[i], 0x1340005);
                    Pos(&s->a6C0[i], ic);
                    ic.y += 19.0f;
                    Pos(&s->a8F0[i], fr);
                    fr.y += 19.0f;
                    to = Add(tp, step);
                    Layout_DrawText(s->lay, &to, &g_LayoutTextScale, it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    V np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DigitSize();
                    Number_DrawEx(D_089BA4B8, &size, &np, it->f50, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&s->a490[i]);
                    Off(&s->a6C0[i]);
                    Off(&s->a8F0[i]);
                }
            }
        }
    } else if (q->v0 == 1) {
        V step(-8.0f, 0.0f);
        V num(0.0f, 0.0f);
        Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A29068), &num);
        num.x -= D_08B654F0 * 7.0f + D_08B654F0;
        num.x -= 2.0f;
        num.y -= 2.0f;
        Color cn = Layout_GetPartColorNamed(s->lay, D_08A29068);
        V fr(0.0f, 0.0f);
        Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A2906C), &fr);
        V3 z;
        Layout_GetPartOffset3Named(s->lay, D_08A2906C, &z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Equip_CountOwnedAll();
        if (n >= 8)
            n = 7;
        if (n <= 0) {
            V e(0.0f, 0.0f);
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A29064), &e);
            Color ec = Layout_GetPartColorNamed(s->lay, D_08A29064);
            Layout_DrawText(s->lay, &e, &g_LayoutTextScale, D_089A7898, ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                Item *it = 0;
                int qty = 0;
                if (Equip_GetOwned(q->v4 + i, &it, &qty)) {
                    V to;
                    V size;
                    V tp(0.0f, 0.0f);
                    Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A29064), &tp);
                    Color c = Layout_GetPartColorNamed(s->lay, D_08A29064);
                    Color c2 = cn;
                    if (!Shop_CanSellEquip(it)) {
                        unsigned int k = D_089BB8D0;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&s->a490[i], c2.word);
                        Col(&s->a6C0[i], c.word);
                        Col(&s->a8F0[i], c.word);
                    } else {
                        Col(&s->a6C0[i], c.word);
                        Col(&s->a8F0[i], c.word);
                        if (i == q->v5) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&s->a490[i], c2.word);
                    }
                    Pos(&s->a490[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&s->a6C0[i], 0x1340005);
                    Pos(&s->a6C0[i], ic);
                    ic.y += 19.0f;
                    Pos(&s->a8F0[i], fr);
                    fr.y += 19.0f;
                    to = Add(tp, step);
                    Layout_DrawText(s->lay, &to, &g_LayoutTextScale, it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    V np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DigitSize();
                    Number_DrawEx(D_089BA4B8, &size, &np, it->f54, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&s->a490[i]);
                    Off(&s->a6C0[i]);
                    Off(&s->a8F0[i]);
                }
            }
        }
    }
}
