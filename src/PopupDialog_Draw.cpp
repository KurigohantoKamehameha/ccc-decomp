#include "game/layout.h"
#include "game/gfx_vertex.h"
#include "game/selection_parts.h"
#include "game/libc_funcs.h"
#include "game/chunk_funcs.h"
#include "game/text_funcs.h"

struct Point {
    float x;
    float y;

    Point() {}

    void Set(float a, float b)
    {
        x = a;
        y = b;
    }

    void SetR(const float &a, const float &b)
    {
        x = a;
        y = b;
    }

    void SetYX(float a, float b)
    {
        y = b;
        x = a;
    }

    void X(float a) { x = a; }

    void Y(float a) { y = a; }

    Point(float px, float py) : x(px), y(py) {}
} __attribute__((aligned(16)));

extern "C" Point *Vfpu_Vec2Add(Point *, const Point *, const Point *);

inline Point operator+(const Point &a, const Point &b)
{
    Point r;
    Vfpu_Vec2Add(&r, &a, &b);
    return r;
}

inline Point &operator+=(Point &pos, const Point &offset)
{
    pos = pos + offset;
    return pos;
}

struct Color {
    unsigned int v;
};

struct LayoutView : Layout {
    void SetC(Color c);
};

struct S {
    char p[0x10];
    LayoutView l10, l70;
    Point offset;
    const char *messages[6];
    int noPause, mode, state, choice, yesSound, noSound;
    float fade;
    int layer, icon1, icon2;
    bool hideDim, motionStarted;
};

extern "C" {
extern int g_GameState;
extern const TexColorVertex g_DialogDimQuad[4];
extern const float g_DefaultTextSize;
extern Point g_LayoutTextScale;
extern const char *g_PopupDialogSharCsr00Part, *g_PopupDialogFont00Part, *g_PopupDialogFont01Part,
    *g_PopupDialogFont02Part, *g_PopupDialogFont03Part, *g_PopupDialogFont04Part, *g_PopupDialogFont05Part,
    *g_PopupDialogFont03Part2, *g_PopupDialogFont04Part2, *g_PopupDialogFont05Part2;
int Gfx_DrawPoly(TexColorVertex *, int, int, int, int, int, float, float);
void Layout_SetLayer(Layout *, int);
void Layout_SetPriority(Layout *, int);
void Layout_Draw(Layout *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Layout_SetPartColor(Layout *, int, Color);
void MenuIndicator_Draw(Layout *);
void Layout_DrawTextNamed(
    Layout *, const char *, const Point *, const char *, const Point *, int, int, unsigned int, bool);
void Layout_GetPartPos(Layout *, int, Point *);
int Gfx_DrawSprite(unsigned int, int, int, int, float, float, float, float, float, int, int);
void Layout_DrawText(Layout *, const Point *, const Point *, const char *, unsigned int, int, int);
}

inline void LayoutView::SetC(Color c)
{
    for (int i = 0; i < partCount; i++)
        Layout_SetPartColor(this, i, c);
}

inline void SetP(Point &a, const Point &b)
{
    a = b;
}

struct Two {
    int a, b;

    Two() {}

    Two(unsigned int p, unsigned int q)
    {
        a = p;
        b = q;
    }
};

inline float Half(const char *t, int line)
{
    return Text_Measure(t, g_DefaultTextSize, line) >> 1;
}

extern "C" void PopupDialog_Draw(S *s)
{
    if ((s->mode != 0 || g_GameState == 0) && s->mode != -1 && s->state != 0) {
        Layout *l = &s->l10;
        if (s->mode != 0 && !s->hideDim) {
            TexColorVertex v[4];
            memcpy(v, g_DialogDimQuad, sizeof(v));
            int a = (int)(s->fade * 102.0f);
            for (int i = 0; i < 4; i++) {
                unsigned char al = a;
                v[i].color = al << 24;
            }
            Gfx_DrawPoly(v, 0, 0, -1, s->layer, 9, 0.0f, 0.0f);
        }
        Layout_SetLayer(l, s->layer);
        Layout_SetPriority(l, 10);
        SetP(*(Point *)&s->l10.pos, s->offset);
        Layout_Draw(l);
        Color c = Layout_GetPartColorNamed(l, g_PopupDialogSharCsr00Part);
        s->l70.SetC(c);
        MenuIndicator_Draw(&s->l70);
        switch (s->mode) {
        case 1: {
            float half = Half(s->messages[0], -1);
            Point pos;
            const char *t = s->messages[0];
            Point off;
            off.Set(-half, 0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont00Part, &g_LayoutTextScale, s->messages[0],
                &(pos = off + s->offset), 16, 3, -1, false);
            Point at(0.0f, 0.0f);
            Color c = Layout_GetPartColorNamed(l, g_PopupDialogFont00Part);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)g_PopupDialogFont00Part), &at);
            at.x -= half;
            at += s->offset;
            if (s->icon1 != -1) {
                float x = at.x + 4.0f, y = at.y - 1.0f;
                Gfx_DrawSprite(c.v, 0, 0, s->icon1, x, y, 1.0f, 1.0f, 0.0f, s->layer, 15);
            }
            break;
        }
        case 0:
        case 2: {
            const char *n0 = g_PopupDialogFont01Part, *n1 = g_PopupDialogFont02Part;
            float h0 = Half(s->messages[0], 0);
            float h1 = Half(s->messages[1], -1);
            if (!s->messages[1])
                h1 = Half(s->messages[0], 1);
            Point p0(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)n0), &p0);
            Color c = Layout_GetPartColorNamed(l, n0);
            Point p1(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)n1), &p1);
            p0.x -= h0;
            p1.x -= h1;
            p0 += s->offset;
            p1 += s->offset;
            Point sz(g_LayoutTextScale.x, p1.y - p0.y);
            Layout_DrawText(l, &p0, &sz, s->messages[0], c.v, 16, 3);
            Layout_DrawText(l, &p1, &g_LayoutTextScale, s->messages[1], c.v, 16, 3);
            if (s->icon1 != -1)
                Gfx_DrawSprite(c.v, 0, 0, s->icon1, p0.x + 4.0f, p0.y - 1.0f, 1.0f, 1.0f, 0.0f, s->layer, 15);
            if (s->icon2 != -1)
                Gfx_DrawSprite(c.v, 0, 0, s->icon2, p1.x + 4.0f, p1.y - 1.0f, 1.0f, 1.0f, 0.0f, s->layer, 15);
            break;
        }
        case 3:
        case 4: {
            float half = Half(s->messages[0], -1);
            Point pos;
            const char *t = s->messages[0];
            Point off;
            off.Set(-half, 0.0f);
            Two col;
            Layout_DrawTextNamed(l, g_PopupDialogFont03Part, &g_LayoutTextScale, s->messages[0],
                &(pos = off + s->offset), 16, 3, -1, false);
            const char *ta = (const char *)Chunk_Find(s, 0);
            const char *tb = (const char *)Chunk_Find(s, 1);
            half = Half(tb, -1);
            if (s->choice == 0) {
                col.a = 0xFF48300D;
                col.b = 0xFFA3B33E;
            } else {
                col.a = 0xFFA3B33E;
                col.b = 0xFF48300D;
            }
            int al = 3;
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(
                l, g_PopupDialogFont04Part, &g_LayoutTextScale, ta, &(pos = off + s->offset), 16, al, col.a, true);
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(
                l, g_PopupDialogFont05Part, &g_LayoutTextScale, tb, &(pos = off + s->offset), 16, al, col.b, true);
            break;
        }
        case 5:
        case 6: {
            float h0 = Half(s->messages[0], 0);
            float h1 = Half(s->messages[1], -1);
            if (!s->messages[1])
                h1 = Half(s->messages[0], 1);
            Point pos;
            Point off;
            Point p(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)g_PopupDialogFont03Part2), &p);
            Point p0(p);
            Point p1(p);
            p1.y += 18.0f;
            Color c = Layout_GetPartColorNamed(l, g_PopupDialogFont03Part2);
            p0.x -= h0;
            p0 += s->offset;
            Point sz(g_LayoutTextScale.x, g_LayoutTextScale.y);
            Layout_DrawText(l, &p0, &sz, s->messages[0], c.v, 16, 3);
            p1.x -= h1;
            p1 += s->offset;
            Layout_DrawText(l, &p1, &g_LayoutTextScale, s->messages[1], c.v, 16, 3);
            Two col;
            const char *ta = (const char *)Chunk_Find(s, 0);
            const char *tb = (const char *)Chunk_Find(s, 1);
            float half = Half(tb, -1);
            if (s->choice == 0) {
                col.a = 0xFF48300D;
                col.b = 0xFFA3B33E;
            } else {
                col.a = 0xFFA3B33E;
                col.b = 0xFF48300D;
            }
            int al = 3;
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(
                l, g_PopupDialogFont04Part2, &g_LayoutTextScale, ta, &(pos = off + s->offset), 16, al, col.a, true);
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(
                l, g_PopupDialogFont05Part2, &g_LayoutTextScale, tb, &(pos = off + s->offset), 16, al, col.b, true);
            break;
        }
        }
    }
}
