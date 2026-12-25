#include "game/layout.h"
#include "game/gfx_vertex.h"
#include "game/selection_parts.h"
#include "game/libc_funcs.h"
#include "game/chunk_funcs.h"
#include "game/text_funcs.h"
#include "game/layout_globals.h"
#include "game/popup_dialog_globals.h"
#include "game/text_globals.h"
#include "game/save.h"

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

struct LayoutView : Layout {
    void SetC(LayoutColor c);
};

struct PopupDialog {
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
extern const TexColorVertex g_DialogDimQuad[4];
extern const char *g_PopupDialogFont00Part, *g_PopupDialogFont01Part, *g_PopupDialogFont02Part,
    *g_PopupDialogFont03Part, *g_PopupDialogFont04Part, *g_PopupDialogFont05Part, *g_PopupDialogFont03Part2,
    *g_PopupDialogFont04Part2, *g_PopupDialogFont05Part2;
int Gfx_DrawPoly(TexColorVertex *, float, float, int, int, int, int, int);
void Layout_SetLayer(Layout *, int);
void Layout_SetPriority(Layout *, int);
void Layout_Draw(Layout *);
LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
void Layout_SetPartColor(Layout *, int, LayoutColor);
void MenuIndicator_Draw(Layout *);
void Layout_DrawTextNamed(
    Layout *, const char *, const Point *, const char *, const Point *, int, int, unsigned int, bool);
void Layout_GetPartPos(Layout *, int, Point *);
int Gfx_DrawSprite(unsigned int, int, int, int, float, float, float, float, float, int, int);
void Layout_DrawText(Layout *, const Point *, const Point *, const char *, unsigned int, int, int);
}

inline void LayoutView::SetC(LayoutColor c)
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

extern "C" void PopupDialog_Draw(PopupDialog *popupDialog)
{
    if ((popupDialog->mode != 0 || (*(int *)&g_GameState) == 0) && popupDialog->mode != -1 && popupDialog->state != 0) {
        Layout *l = &popupDialog->l10;
        if (popupDialog->mode != 0 && !popupDialog->hideDim) {
            TexColorVertex v[4];
            memcpy(v, g_DialogDimQuad, sizeof(v));
            int a = (int)(popupDialog->fade * 102.0f);
            for (int i = 0; i < 4; i++) {
                unsigned char al = a;
                v[i].color = al << 24;
            }
            Gfx_DrawPoly(v, 0.0f, 0.0f, 0, 0, -1, popupDialog->layer, 9);
        }
        Layout_SetLayer(l, popupDialog->layer);
        Layout_SetPriority(l, 10);
        SetP(*(Point *)&popupDialog->l10.pos, popupDialog->offset);
        Layout_Draw(l);
        LayoutColor c = Layout_GetPartColorNamed(l, g_PopupDialogSharCsr00Part);
        popupDialog->l70.SetC(c);
        MenuIndicator_Draw(&popupDialog->l70);
        switch (popupDialog->mode) {
        case 1: {
            float half = Half(popupDialog->messages[0], -1);
            Point pos;
            const char *t = popupDialog->messages[0];
            Point off;
            off.Set(-half, 0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont00Part, (const Point *)&g_LayoutTextScale,
                popupDialog->messages[0], &(pos = off + popupDialog->offset), 16, 3, -1, false);
            Point at(0.0f, 0.0f);
            LayoutColor c = Layout_GetPartColorNamed(l, g_PopupDialogFont00Part);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)g_PopupDialogFont00Part), &at);
            at.x -= half;
            at += popupDialog->offset;
            if (popupDialog->icon1 != -1) {
                float x = at.x + 4.0f, y = at.y - 1.0f;
                Gfx_DrawSprite(c.word, 0, 0, popupDialog->icon1, x, y, 1.0f, 1.0f, 0.0f, popupDialog->layer, 15);
            }
            break;
        }
        case 0:
        case 2: {
            const char *n0 = g_PopupDialogFont01Part, *n1 = g_PopupDialogFont02Part;
            float h0 = Half(popupDialog->messages[0], 0);
            float h1 = Half(popupDialog->messages[1], -1);
            if (!popupDialog->messages[1])
                h1 = Half(popupDialog->messages[0], 1);
            Point p0(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)n0), &p0);
            LayoutColor c = Layout_GetPartColorNamed(l, n0);
            Point p1(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)n1), &p1);
            p0.x -= h0;
            p1.x -= h1;
            p0 += popupDialog->offset;
            p1 += popupDialog->offset;
            Point sz(g_LayoutTextScale.x, p1.y - p0.y);
            Layout_DrawText(l, &p0, &sz, popupDialog->messages[0], c.word, 16, 3);
            Layout_DrawText(l, &p1, (const Point *)&g_LayoutTextScale, popupDialog->messages[1], c.word, 16, 3);
            if (popupDialog->icon1 != -1)
                Gfx_DrawSprite(c.word, 0, 0, popupDialog->icon1, p0.x + 4.0f, p0.y - 1.0f, 1.0f, 1.0f, 0.0f,
                    popupDialog->layer, 15);
            if (popupDialog->icon2 != -1)
                Gfx_DrawSprite(c.word, 0, 0, popupDialog->icon2, p1.x + 4.0f, p1.y - 1.0f, 1.0f, 1.0f, 0.0f,
                    popupDialog->layer, 15);
            break;
        }
        case 3:
        case 4: {
            float half = Half(popupDialog->messages[0], -1);
            Point pos;
            const char *t = popupDialog->messages[0];
            Point off;
            off.Set(-half, 0.0f);
            Two col;
            Layout_DrawTextNamed(l, g_PopupDialogFont03Part, (const Point *)&g_LayoutTextScale,
                popupDialog->messages[0], &(pos = off + popupDialog->offset), 16, 3, -1, false);
            const char *ta = (const char *)Chunk_Find(popupDialog, 0);
            const char *tb = (const char *)Chunk_Find(popupDialog, 1);
            half = Half(tb, -1);
            if (popupDialog->choice == 0) {
                col.a = 0xFF48300D;
                col.b = 0xFFA3B33E;
            } else {
                col.a = 0xFFA3B33E;
                col.b = 0xFF48300D;
            }
            int al = 3;
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont04Part, (const Point *)&g_LayoutTextScale, ta,
                &(pos = off + popupDialog->offset), 16, al, col.a, true);
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont05Part, (const Point *)&g_LayoutTextScale, tb,
                &(pos = off + popupDialog->offset), 16, al, col.b, true);
            break;
        }
        case 5:
        case 6: {
            float h0 = Half(popupDialog->messages[0], 0);
            float h1 = Half(popupDialog->messages[1], -1);
            if (!popupDialog->messages[1])
                h1 = Half(popupDialog->messages[0], 1);
            Point pos;
            Point off;
            Point p(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, (int)g_PopupDialogFont03Part2), &p);
            Point p0(p);
            Point p1(p);
            p1.y += 18.0f;
            LayoutColor c = Layout_GetPartColorNamed(l, g_PopupDialogFont03Part2);
            p0.x -= h0;
            p0 += popupDialog->offset;
            Point sz(g_LayoutTextScale.x, g_LayoutTextScale.y);
            Layout_DrawText(l, &p0, &sz, popupDialog->messages[0], c.word, 16, 3);
            p1.x -= h1;
            p1 += popupDialog->offset;
            Layout_DrawText(l, &p1, (const Point *)&g_LayoutTextScale, popupDialog->messages[1], c.word, 16, 3);
            Two col;
            const char *ta = (const char *)Chunk_Find(popupDialog, 0);
            const char *tb = (const char *)Chunk_Find(popupDialog, 1);
            float half = Half(tb, -1);
            if (popupDialog->choice == 0) {
                col.a = 0xFF48300D;
                col.b = 0xFFA3B33E;
            } else {
                col.a = 0xFFA3B33E;
                col.b = 0xFF48300D;
            }
            int al = 3;
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont04Part2, (const Point *)&g_LayoutTextScale, ta,
                &(pos = off + popupDialog->offset), 16, al, col.a, true);
            off.X(-half);
            off.Y(0.0f);
            Layout_DrawTextNamed(l, g_PopupDialogFont05Part2, (const Point *)&g_LayoutTextScale, tb,
                &(pos = off + popupDialog->offset), 16, al, col.b, true);
            break;
        }
        }
    }
}
