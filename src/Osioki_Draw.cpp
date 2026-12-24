#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) VZ : Vec2WA { VZ() { x = 0.0f; y = 0.0f; } };
union Color { int word; unsigned char rgba[4]; };
struct Msg { int a, b; unsigned char c, d; Msg() {} Msg(const Msg &o) { a = o.a; b = o.b; c = o.c; d = o.d; } };
struct S { char p[0x50]; Layout l50, lB0, l110, l170, l1D0, l230, l290; char f2F0[0xC]; char seq[0x14]; Msg msg; int f31C, f320, f324, f328, f32C; Vec2WA f330; };
extern S *g_Osioki; extern const char Osioki_UpdateOpen_method[1], Osioki_UpdateMain_method[1], Osioki_UpdateClose_method[1], s_list_add02_01[1], s_list_add02_02[1], s_cursor00[1]; extern const char *g_OsiokiListFont00Part, *g_OsiokiListFont01Part, *g_OsiokiListFont02Part, *g_OsiokiListFont00Part2; extern int g_LayoutHidden; extern Vec2WA g_LayoutTextScale;
bool Osioki_IsState(void *, const char *); void Layout_Draw(Layout *); void Layout_ShowPartNamed(Layout *, const char *, bool); bool Layout_HasFlags(Layout *, int); int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, Vec2WA *); Color Layout_GetPartColorNamed(Layout *, const char *); const char *Chunk_Find(void *, int); void Layout_DrawText(Layout *, Vec2WA *, Vec2WA *, const char *, Color, int, int); void Layout_SetPartColor(Layout *, int, Color);
}
extern "C" void Osioki_Draw(S *s)
{
    Msg prev(g_Osioki->msg);
    if (Osioki_IsState(s->seq, Osioki_UpdateOpen_method) || Osioki_IsState(s->seq, Osioki_UpdateMain_method) || Osioki_IsState(s->seq, Osioki_UpdateClose_method)) {
        Msg cur(s->msg);
        int which = cur.a;
        Layout_Draw(&s->l230);
        Layout_Draw(&s->l1D0);
        Layout_Draw(&s->l170);
        Layout *l = &s->lB0;
        Layout_ShowPartNamed(l, s_list_add02_01, which == 0);
        Layout_ShowPartNamed(l, s_list_add02_02, which == 1);
        Layout_Draw(l);
        if (!Layout_HasFlags(l, g_LayoutHidden)) {
            if (s->f31C == 4) {
                VZ p;
                Layout_GetPartPos(l, Layout_FindPart(l, g_OsiokiListFont00Part), &p);
                p.y += g_LayoutTextScale.y * 0.5f;
                Color c = Layout_GetPartColorNamed(l, g_OsiokiListFont00Part);
                int id = s->f324 * 13;
                const char *t = Chunk_Find(s->f2F0, id);
                if (t)
                    Layout_DrawText(l, &p, &g_LayoutTextScale, t, c, 0, 3);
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
                    Layout_GetPartPos(l, Layout_FindPart(l, g_OsiokiListFont01Part), &p);
                    p.y += g_LayoutTextScale.y * 0.5f;
                    Color c = Layout_GetPartColorNamed(l, g_OsiokiListFont01Part);
                    if (which == 0) {
                        c.rgba[0] = 0x4C;
                        c.rgba[1] = 6;
                        c.rgba[2] = 6;
                    }
                    const char *t = Chunk_Find(s->f2F0, s->f324 * 13 + a);
                    if (t)
                        Layout_DrawText(l, &p, &g_LayoutTextScale, t, c, 0, 3);
                    {
                        VZ p;
                        Layout_GetPartPos(l, Layout_FindPart(l, g_OsiokiListFont02Part), &p);
                        p.y += g_LayoutTextScale.y * 0.5f;
                        Color c = Layout_GetPartColorNamed(l, g_OsiokiListFont02Part);
                        if (which == 1) {
                            c.rgba[0] = 0x4C;
                            c.rgba[1] = 6;
                            c.rgba[2] = 6;
                        }
                        const char *t = Chunk_Find(s->f2F0, s->f324 * 13 + b);
                        if (t)
                            Layout_DrawText(l, &p, &g_LayoutTextScale, t, c, 0, 3);
                    }
                } else {
                    VZ p;
                    Layout_GetPartPos(l, Layout_FindPart(l, g_OsiokiListFont00Part2), &p);
                    p.y += g_LayoutTextScale.y * 0.5f;
                    Color c = Layout_GetPartColorNamed(l, g_OsiokiListFont00Part2);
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
                        Layout_DrawText(l, &p, &g_LayoutTextScale, t, c, 0, 3);
                }
            }
            Color cc = Layout_GetPartColorNamed(l, s_cursor00);
            int n = s->l110.partCount;
            for (int i = 0; i < n; i++)
                Layout_SetPartColor(&s->l110, i, cc);
            *(Vec2WA *)&s->l110.pos = s->f330;
            Layout_Draw(&s->l110);
        }
        Layout_Draw(&s->l290);
        Layout_Draw(&s->l50);
    }
}
