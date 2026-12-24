#include "game/layout.h"

struct Point { float x; float y; Point() {} void Set(float a, float b) { x = a; y = b; } void SetR(const float &a, const float &b) { x = a; y = b; } void SetYX(float a, float b) { y = b; x = a; } void X(float a) { x = a; } void Y(float a) { y = a; } Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
extern "C" Point *func_089986A8(Point *, const Point *, const Point *);
inline Point operator+(const Point &a, const Point &b) { Point r; func_089986A8(&r, &a, &b); return r; }
inline Point &operator+=(Point &pos, const Point &offset) { pos = pos + offset; return pos; }
struct PointN : Point { PointN(float h) { x = -h; y = 0.0f; } };
struct Color { unsigned int v; };
struct LayoutView : Layout { void SetC(Color c); };
struct Vertex { float u, v; unsigned int c; float x, y, z; };
struct S { char p[0x10]; LayoutView l10, l70; Point offset; const char *fE0[6]; int fF8, fFC, f100, f104, f108, f10C; float f110; int f114, f118, f11C; bool f120, f121; };
extern "C" {
extern int g_GameState; extern const Vertex g_DialogDimQuad[4]; extern const float g_DefaultTextSize; extern Point g_LayoutTextScale;
extern const char *g_PopupDialogSharCsr00Part, *g_PopupDialogFont00Part, *g_PopupDialogFont01Part, *g_PopupDialogFont02Part, *g_PopupDialogFont03Part, *g_PopupDialogFont04Part, *g_PopupDialogFont05Part, *g_PopupDialogFont03Part2, *g_PopupDialogFont04Part2, *g_PopupDialogFont05Part2;
void *memcpy(void *, const void *, unsigned int); int Gfx_DrawPoly(Vertex *, int, int, int, int, int, float, float); void Layout_SetLayer(Layout *, int); void Layout_SetPriority(Layout *, int); void Layout_Draw(Layout *); Color Layout_GetPartColorNamed(Layout *, const char *); void Layout_SetPartColor(Layout *, int, Color); void MenuIndicator_Draw(Layout *);
int Text_Measure(const char *, int, int); void Layout_DrawTextNamed(Layout *, const char *, const Point *, const char *, const Point *, int, int, unsigned int, bool); int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, Point *); int Gfx_DrawSprite(unsigned int, int, int, int, float, float, float, float, float, int, int); void Layout_DrawText(Layout *, const Point *, const Point *, const char *, unsigned int, int, int); const char *Chunk_Find(S *, int);
}
inline void LayoutView::SetC(Color c) { for (int i = 0; i < partCount; i++) Layout_SetPartColor(this, i, c); }
inline void SetP(Point &a, const Point &b) { a = b; }
struct Two { int a, b; Two() {} Two(unsigned int p, unsigned int q) { a = p; b = q; } };
inline float Half(const char *t, int line) { return Text_Measure(t, g_DefaultTextSize, line) >> 1; }
extern "C" void PopupDialog_Draw(S *s)
{
    if ((s->fFC != 0 || g_GameState == 0) && s->fFC != -1 && s->f100 != 0) {
        Layout *l = &s->l10;
        if (s->fFC != 0 && !s->f120) {
            Vertex v[4];
            memcpy(v, g_DialogDimQuad, sizeof(v));
            int a = (int)(s->f110 * 102.0f);
            for (int i = 0; i < 4; i++) { unsigned char al = a; v[i].c = al << 24; }
            Gfx_DrawPoly(v, 0, 0, -1, s->f114, 9, 0.0f, 0.0f);
        }
        Layout_SetLayer(l, s->f114);
        Layout_SetPriority(l, 10);
        SetP(*(Point *)&s->l10.pos, s->offset);
        Layout_Draw(l);
        Color c = Layout_GetPartColorNamed(l, g_PopupDialogSharCsr00Part);
        s->l70.SetC(c);
        MenuIndicator_Draw(&s->l70);
        switch (s->fFC) {
        case 1: {
            float half = Half(s->fE0[0], -1);
            Point pos;
            const char *t = s->fE0[0]; Point off; off.Set(-half, 0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont00Part, &g_LayoutTextScale, s->fE0[0], &(pos = off + s->offset), 16, 3, -1, false);
            Point at(0.0f, 0.0f);
            Color c = Layout_GetPartColorNamed(l, g_PopupDialogFont00Part);
            Layout_GetPartPos(l, Layout_FindPart(l, g_PopupDialogFont00Part), &at);
            at.x -= half;
            at += s->offset;
            if (s->f118 != -1) { float x = at.x + 4.0f, y = at.y - 1.0f; Gfx_DrawSprite(c.v, 0, 0, s->f118, x, y, 1.0f, 1.0f, 0.0f, s->f114, 15); }
            break;
        }
        case 0: case 2: {
            const char *n0 = g_PopupDialogFont01Part, *n1 = g_PopupDialogFont02Part;
            float h0 = Half(s->fE0[0], 0);
            float h1 = Half(s->fE0[1], -1);
            if (!s->fE0[1]) h1 = Half(s->fE0[0], 1);
            Point p0(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, n0), &p0);
            Color c = Layout_GetPartColorNamed(l, n0);
            Point p1(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, n1), &p1);
            p0.x -= h0;
            p1.x -= h1;
            p0 += s->offset;
            p1 += s->offset;
            Point sz(g_LayoutTextScale.x, p1.y - p0.y);
            Layout_DrawText(l, &p0, &sz, s->fE0[0], c.v, 16, 3);
            Layout_DrawText(l, &p1, &g_LayoutTextScale, s->fE0[1], c.v, 16, 3);
            if (s->f118 != -1) Gfx_DrawSprite(c.v, 0, 0, s->f118, p0.x + 4.0f, p0.y - 1.0f, 1.0f, 1.0f, 0.0f, s->f114, 15);
            if (s->f11C != -1) Gfx_DrawSprite(c.v, 0, 0, s->f11C, p1.x + 4.0f, p1.y - 1.0f, 1.0f, 1.0f, 0.0f, s->f114, 15);
            break;
        }
        case 3: case 4: {
            float half = Half(s->fE0[0], -1);
            Point pos;
            const char *t = s->fE0[0]; Point off; off.Set(-half, 0.0f);
            Two col;
            Layout_DrawTextNamed(l, g_PopupDialogFont03Part, &g_LayoutTextScale, s->fE0[0], &(pos = off + s->offset), 16, 3, -1, false);
            const char *ta = Chunk_Find(s, 0);
            const char *tb = Chunk_Find(s, 1);
half = Half(tb, -1); if (s->f104 == 0) { col.a = 0xFF48300D; col.b = 0xFFA3B33E; } else { col.a = 0xFFA3B33E; col.b = 0xFF48300D; } int al = 3; off.X(-half); off.Y(0.0f); Layout_DrawTextNamed(l, g_PopupDialogFont04Part, &g_LayoutTextScale, ta, &(pos = off + s->offset), 16, al, col.a, true);
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont05Part, &g_LayoutTextScale, tb, &(pos = off + s->offset), 16, al, col.b, true);
            break;
        }
        case 5: case 6: {
            float h0 = Half(s->fE0[0], 0);
            float h1 = Half(s->fE0[1], -1);
            if (!s->fE0[1]) h1 = Half(s->fE0[0], 1);
            Point pos;
            Point off;
            Point p(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, g_PopupDialogFont03Part2), &p);
            Point p0(p);
            Point p1(p);
            p1.y += 18.0f;
            Color c = Layout_GetPartColorNamed(l, g_PopupDialogFont03Part2);
            p0.x -= h0;
            p0 += s->offset;
            Point sz(g_LayoutTextScale.x, g_LayoutTextScale.y);
            Layout_DrawText(l, &p0, &sz, s->fE0[0], c.v, 16, 3);
            p1.x -= h1;
            p1 += s->offset;
            Layout_DrawText(l, &p1, &g_LayoutTextScale, s->fE0[1], c.v, 16, 3);
            Two col;
            const char *ta = Chunk_Find(s, 0);
            const char *tb = Chunk_Find(s, 1);
            float half = Half(tb, -1);
            if (s->f104 == 0) {
                col.a = 0xFF48300D;
                col.b = 0xFFA3B33E;
            } else {
                col.a = 0xFFA3B33E;
                col.b = 0xFF48300D;
            }
            int al = 3;
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont04Part2, &g_LayoutTextScale, ta, &(pos = off + s->offset), 16, al, col.a, true);
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont05Part2, &g_LayoutTextScale, tb, &(pos = off + s->offset), 16, al, col.b, true);
            break;
        }
        }
    }
}
