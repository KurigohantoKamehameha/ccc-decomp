#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };
struct Info { int a, b, c, d, e; unsigned char f, g, h, i; Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {} };
struct Lay { char p[0x60]; };
struct Ind { char p[0x24]; int count; char q[0x18]; V pos; };
struct Text { char head[0x30]; char body[0x7D0]; };
struct Ent { int id; char p[0xC]; };
struct S { char p[0x50]; Lay l0, l1, l2, l3, l4; char seq[0x10]; int state; Info info; char q0[4]; Ind ind; char q1[0x30]; char f2E0[0x30]; char f310[0xA90]; Text texts[4]; char q2[0x800]; Ent f35A0[0xF]; char q3[0xC]; int f369C; char q4[0x40]; int f36E0; char q5[0xC]; unsigned char f36F0; };
extern const char D_089B91F8[1], D_089B91F0[1], D_089B9200[1], D_089B9BEC[1], D_089B9BF4[1], D_089B9B9C[1], D_089B9BFC[1];
extern const char *D_08A28EE4, *D_08A28EE8, *D_08A28EEC, *g_LayoutHidden, *D_08A28EF0[9], *D_08A28EBC[10], *D_08A28E30[11], *D_08A28E5C[11], *D_08A28E88[11];
extern float D_089BB8B0; extern int D_08A2E070, D_08A2E074; extern V D_08A2E080, D_08A2E090;
int Sg_IsState(void *, const char *); int Layout_FindPart(void *, const char *); void Layout_GetPartPos(void *, int, V *); void Layout_SetPartPos(void *, int, V *); Color Layout_GetPartColorNamed(void *, const char *); void Layout_SetPartColor(void *, int, int); void MenuIndicator_Draw(Ind *); void FadeRect_Draw(void *); void Layout_ShowPartNamed(void *, const char *, int); const char *Sg_GetEntryLayout(S *, int); int Text_Measure(const char *, int, int); void Layout_DrawText(void *, V *, V *, const char *, int, int, int); void Layout_ClearFlags(void *, const char *); void Layout_SetFlags(void *, const char *); void Layout_SetPartColorNamed(void *, const char *, int); V func_089986A8(const V *, const V *); V func_089986D0(const V *, const V *); const char *Sg_FindEntryText(S *, int); void Layout_DrawTextNamed(void *, const char *, V *, const char *, V *, int, int, int, int); void Gfx_PushScissorRect(float, float, float, float, int, int); void Text_DrawFormattedVec(V *, V *, V *, const char *, int, int, int, int, int); void ScrollBar_SetBarColor(void *, int); void ScrollBar_Draw(void *); void Gfx_PushScreenScissor(int, int); void Layout_Draw(void *); void Sg_PositionProfileIcons(S *);
}
inline V Add(const V &a, const V &b) { V r = func_089986A8(&a, &b); return r; }
inline V Sub(const V &a, const V &b) { V r = func_089986D0(&a, &b); return r; }
inline Info GetInfo(S *s) { return s->info; }
inline void SetCol(Ind *d, Color c) { for (int i = 0; i < d->count; i++) Layout_SetPartColor(d, i, c.word); }
inline void SetPos(Ind *d, const V &v) { d->pos = v; }
inline void Center(V &p, const char *t) { int w = Text_Measure(t, (int)D_089BB8B0, -1); p.x -= w; p.x += D_089BB8B0; }
extern "C" void Sg_DrawProfile(S *s)
{
    if (!GetInfo(s).f)
        return;
    if (!Sg_IsState(s->seq, D_089B91F8) && !Sg_IsState(s->seq, D_089B91F0) && !Sg_IsState(s->seq, D_089B9200))
        return;
    Info cur = s->info;
    int n = s->f369C;
    int rows = n;
    if (rows >= 9)
        rows = 7;
    float off = rows * 10.0f;
    {
        V p(0.0f, 0.0f);
        Layout_GetPartPos(&s->l0, Layout_FindPart(&s->l0, D_08A28EE4), &p);
        p.y -= off;
        p.y += cur.a * 21.0f;
        Layout_SetPartPos(&s->l0, Layout_FindPart(&s->l0, D_08A28EE4), &p);
    }
    {
        V p(0.0f, 0.0f);
        Layout_GetPartPos(&s->l0, Layout_FindPart(&s->l0, D_08A28EE8), &p);
        p.y -= D_089BB8B0 * 0.5f;
        p.y -= off;
        p.y += cur.a * 21.0f;
        Color c = Layout_GetPartColorNamed(&s->l0, D_08A28EE8);
        SetPos(&s->ind, p);
        SetCol(&s->ind, c);
        MenuIndicator_Draw(&s->ind);
    }
    FadeRect_Draw(s->f2E0);
    V size(D_089BB8B0, D_089BB8B0);
    {
        V p(0.0f, 0.0f);
        Layout_GetPartPos(&s->l0, Layout_FindPart(&s->l0, D_08A28EEC), &p);
        p.y += D_089BB8B0 * 0.5f;
        p.y -= off;
        Color c = Layout_GetPartColorNamed(&s->l0, D_08A28EEC);
        int sel = c.rgba[3] << 24 | 0x48300D;
        int norm = c.rgba[3] << 24 | 0xF0F0E1;
        for (unsigned int i = 0; i < 9; i++)
            Layout_ShowPartNamed(&s->l0, D_08A28EF0[i], 0);
        int row = 0;
        for (int i = 0; i < n; i++) {
            int id = s->f35A0[i].id;
            const char *t = Sg_GetEntryLayout(s, id);
            if (t) {
                int col = norm;
                if (i == cur.a)
                    col = sel;
                V q;
                q.x = p.x;
                q.y = p.y;
                Center(q, t);
                Layout_DrawText(&s->l0, &q, &size, t, col, 0, 3);
                V r(0.0f, 0.0f);
                Layout_GetPartPos(&s->l0, Layout_FindPart(&s->l0, D_08A28EF0[row]), &r);
                r.y -= off;
                r.y += row * 21.0f;
                Layout_SetPartPos(&s->l0, Layout_FindPart(&s->l0, D_08A28EF0[row]), &r);
                Layout_ShowPartNamed(&s->l0, D_08A28EF0[row], 1);
                p.y += 21.0f;
                row++;
            }
        }
    }
    for (unsigned int i = 0; i < 10; i++)
        Layout_ShowPartNamed(&s->l3, D_08A28EBC[i], 1);
    Layout_ClearFlags(&s->l4, g_LayoutHidden);
    if (s->f36E0 == 1) {
        Color c = Layout_GetPartColorNamed(&s->l1, D_08A28E30[0]);
        if (c.rgba[3] && !cur.b) {
            for (unsigned int i = 0; i < 10; i++)
                Layout_ShowPartNamed(&s->l3, D_08A28EBC[i], 0);
            Layout_SetFlags(&s->l4, g_LayoutHidden);
        }
        for (unsigned int i = 0; i < 11; i++) {
            V r;
            if (cur.c == i) {
                const char *nm = D_08A28E5C[i];
                Color k = Layout_GetPartColorNamed(&s->l1, nm);
                k.rgba[0] = 0xA7;
                k.rgba[1] = 0x46;
                k.rgba[2] = 0x1E;
                k.rgba[3] = (int)((k.rgba[3] / 153.0f) * 255.0f);
                Layout_SetPartColorNamed(&s->l1, nm, k.word);
                V a(0.0f, 0.0f);
                Layout_GetPartPos(&s->l1, Layout_FindPart(&s->l1, D_08A28E88[i]), &a);
                V b(0.0f, 0.0f);
                Layout_GetPartPos(&s->l1, Layout_FindPart(&s->l1, D_089B9BEC), &b);
                V d(0.0f, 0.0f);
                Layout_GetPartPos(&s->l1, Layout_FindPart(&s->l1, D_08A28E88[0]), &d);
                r = Sub(Add(a, b), d);
                Layout_SetPartPos(&s->l1, Layout_FindPart(&s->l1, D_089B9BEC), &r);
            }
        }
        for (unsigned int i = 0; i < 11; i++) {
            int col = 0xFFF0FFFF;
            if (cur.c == i)
                col = 0xFF001D47;
            const char *nm = D_08A28E30[i];
            const char *t = D_089B9BF4;
            const char *g = Sg_FindEntryText(s, i);
            if (g)
                t = g;
            V p(0.0f, 0.0f);
            V un;
            Center(p, t);
            p.y += D_089BB8B0 * 0.5f;
            Layout_DrawTextNamed(&s->l1, nm, &size, t, &p, 16, 3, col, 1);
        }
        Info *in = &s->info;
        if (!D_08A2E070) {
            D_08A2E070 = 1;
            D_08A2E080.x = 1.0f;
            D_08A2E080.y = 1.0f;
        }
        if (!D_08A2E074) {
            D_08A2E074 = 1;
            D_08A2E090.x = D_089BB8B0;
            D_08A2E090.y = D_089BB8B0;
        }
        const char *n1 = D_089B9B9C;
        const char *n2 = D_089B9BFC;
        V z(0.0f, 0.0f);
        switch (cur.e) {
        case 0:
            Layout_DrawTextNamed(&s->l2, n1, &size, s->texts[0].head, &z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = s->texts[0].body;
            V p(0.0f, 0.0f);
            Layout_GetPartPos(&s->l2, Layout_FindPart(&s->l2, n2), &p);
            p.y -= in->d * D_08A2E090.y;
            Color k = Layout_GetPartColorNamed(&s->l2, n2);
            Text_DrawFormattedVec(&p, &D_08A2E080, &D_08A2E090, body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor(s->f310, k.word);
            ScrollBar_Draw(s->f310);
            Gfx_PushScreenScissor(1, 14);
            break;
        case 1:
            {
                Layout_DrawTextNamed(&s->l2, n1, &size, s->texts[1].head, &z, 16, 3, -1, 0);
                Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
                const char *body = s->texts[1].body;
                V p(0.0f, 0.0f);
                Layout_GetPartPos(&s->l2, Layout_FindPart(&s->l2, n2), &p);
                p.y -= in->d * D_08A2E090.y;
                Color k = Layout_GetPartColorNamed(&s->l2, n2);
                Text_DrawFormattedVec(&p, &D_08A2E080, &D_08A2E090, body, 28, k.word, 1, 14, 0);
                ScrollBar_SetBarColor(s->f310, k.word);
                ScrollBar_Draw(s->f310);
                Gfx_PushScreenScissor(1, 14);
                break;
            }
        case 2:
            {
                Layout_DrawTextNamed(&s->l2, n1, &size, s->texts[2].head, &z, 16, 3, -1, 0);
                Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
                const char *body = s->texts[2].body;
                V p(0.0f, 0.0f);
                Layout_GetPartPos(&s->l2, Layout_FindPart(&s->l2, n2), &p);
                p.y -= in->d * D_08A2E090.y;
                Color k = Layout_GetPartColorNamed(&s->l2, n2);
                Text_DrawFormattedVec(&p, &D_08A2E080, &D_08A2E090, body, 28, k.word, 1, 14, 0);
                ScrollBar_SetBarColor(s->f310, k.word);
                ScrollBar_Draw(s->f310);
                Gfx_PushScreenScissor(1, 14);
                break;
            }
        case 3:
            {
                Layout_DrawTextNamed(&s->l2, n1, &size, s->texts[3].head, &z, 16, 3, -1, 0);
                Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
                const char *body = s->texts[3].body;
                V p(0.0f, 0.0f);
                Layout_GetPartPos(&s->l2, Layout_FindPart(&s->l2, n2), &p);
                p.y -= in->d * D_08A2E090.y;
                Color k = Layout_GetPartColorNamed(&s->l2, n2);
                Text_DrawFormattedVec(&p, &D_08A2E080, &D_08A2E090, body, 28, k.word, 1, 14, 0);
                ScrollBar_SetBarColor(s->f310, k.word);
                ScrollBar_Draw(s->f310);
                Gfx_PushScreenScissor(1, 14);
                break;
            }
        }
    }
    Layout_Draw(&s->l2);
    Layout_Draw(&s->l1);
    Layout_Draw(&s->l0);
    if (s->f36E0 == 1) {
        Layout_Draw(&s->l3);
        Sg_PositionProfileIcons(s);
        if (s->f36F0)
            Layout_Draw(&s->l4);
    }
}
