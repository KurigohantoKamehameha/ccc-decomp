#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) VZ : Vec2WA { VZ() { x = 0.0f; y = 0.0f; } };
union Color { int word; unsigned char rgba[4]; };
struct Msg { int a, b; unsigned char c, d; Msg() {} Msg(const Msg &o) { a = o.a; b = o.b; c = o.c; d = o.d; } };
struct Lay { char p[0x24]; int count; char q[0x18]; Vec2WA pos; char r[0x10]; };
struct S { char p[0x50]; Lay l50, lB0, l110, l170, l1D0, l230, l290; char f2F0[0xC]; char seq[0x14]; Msg msg; int f31C, f320, f324, f328, f32C; Vec2WA f330; };
extern S *D_08B65510; extern const char D_089B8AA0[1], D_089B8A98[1], D_089B8AA8[1], D_089B8BE8[1], D_089B8BF8[1], D_089B8BD4[1]; extern const char *D_08A28D4C, *D_08A28D50, *D_08A28D54, *D_08A28D58; extern int D_08A29338; extern Vec2WA D_08B64F60;
bool Osioki_IsState(void *, const char *); void Layout_Draw(void *); void Layout_ShowPartNamed(void *, const char *, bool); bool func_088B8838(void *, int); int Layout_FindPart(void *, const char *); void Layout_GetPartPos(void *, int, Vec2WA *); Color Layout_GetPartColorNamed(void *, const char *); const char *Chunk_Find(void *, int); void Layout_DrawText(void *, Vec2WA *, Vec2WA *, const char *, Color, int, int); void Layout_SetPartColor(void *, int, Color);
}
extern "C" void func_088994A0(S *s)
{
    Msg prev(D_08B65510->msg);
    if (Osioki_IsState(s->seq, D_089B8AA0) || Osioki_IsState(s->seq, D_089B8A98) || Osioki_IsState(s->seq, D_089B8AA8)) {
        Msg cur(s->msg);
        int which = cur.a;
        Layout_Draw(&s->l230);
        Layout_Draw(&s->l1D0);
        Layout_Draw(&s->l170);
        Lay *l = &s->lB0;
        Layout_ShowPartNamed(l, D_089B8BE8, which == 0);
        Layout_ShowPartNamed(l, D_089B8BF8, which == 1);
        Layout_Draw(l);
        if (!func_088B8838(l, D_08A29338)) {
            if (s->f31C == 4) {
                VZ p;
                Layout_GetPartPos(l, Layout_FindPart(l, D_08A28D4C), &p);
                p.y += D_08B64F60.y * 0.5f;
                Color c = Layout_GetPartColorNamed(l, D_08A28D4C);
                int id = s->f324 * 13;
                const char *t = Chunk_Find(s->f2F0, id);
                if (t)
                    Layout_DrawText(l, &p, &D_08B64F60, t, c, 0, 3);
            } else if (s->f31C == 5 || s->f31C == 6 || s->f31C == 7 || s->f31C == 8 || s->f31C == 13 || s->f31C == 14) {
                if (s->f320 == 0) {
                    int a = 1, b = 2;
                    if (s->f31C == 6) {
                        a = 3;
                        b = 4;
                    } else if (s->f31C == 7) {
                        a = 5;
                        b = 6;
                    } else if (s->f31C == 8) {
                        a = 7;
                        b = 8;
                    } else if (s->f31C == 13) {
                        a = 9;
                        b = 10;
                    } else if (s->f31C == 14) {
                        a = 11;
                        b = 12;
                    }
                    VZ p;
                    Layout_GetPartPos(l, Layout_FindPart(l, D_08A28D50), &p);
                    p.y += D_08B64F60.y * 0.5f;
                    Color c = Layout_GetPartColorNamed(l, D_08A28D50);
                    if (which == 0) {
                        c.rgba[0] = 0x4C;
                        c.rgba[1] = 6;
                        c.rgba[2] = 6;
                    }
                    const char *t = Chunk_Find(s->f2F0, s->f324 * 13 + a);
                    if (t)
                        Layout_DrawText(l, &p, &D_08B64F60, t, c, 0, 3);
                    {
                        VZ p;
                        Layout_GetPartPos(l, Layout_FindPart(l, D_08A28D54), &p);
                        p.y += D_08B64F60.y * 0.5f;
                        Color c = Layout_GetPartColorNamed(l, D_08A28D54);
                        if (which == 1) {
                            c.rgba[0] = 0x4C;
                            c.rgba[1] = 6;
                            c.rgba[2] = 6;
                        }
                        const char *t = Chunk_Find(s->f2F0, s->f324 * 13 + b);
                        if (t)
                            Layout_DrawText(l, &p, &D_08B64F60, t, c, 0, 3);
                    }
                } else {
                    VZ p;
                    Layout_GetPartPos(l, Layout_FindPart(l, D_08A28D58), &p);
                    p.y += D_08B64F60.y * 0.5f;
                    Color c = Layout_GetPartColorNamed(l, D_08A28D58);
                    int k = 1;
                    if (s->f31C == 6)
                        k = 3;
                    else if (s->f31C == 7)
                        k = 5;
                    else if (s->f31C == 8)
                        k = 7;
                    else if (s->f31C == 13)
                        k = 9;
                    else if (s->f31C == 14)
                        k = 11;
                    const char *t = Chunk_Find(s->f2F0, s->f324 * 13 + k);
                    if (t)
                        Layout_DrawText(l, &p, &D_08B64F60, t, c, 0, 3);
                }
            }
            Color cc = Layout_GetPartColorNamed(l, D_089B8BD4);
            int n = s->l110.count;
            for (int i = 0; i < n; i++)
                Layout_SetPartColor(&s->l110, i, cc);
            s->l110.pos = s->f330;
            Layout_Draw(&s->l110);
        }
        Layout_Draw(&s->l290);
        Layout_Draw(&s->l50);
    }
}
