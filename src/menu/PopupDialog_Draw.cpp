#include "game/ref.h"
#include "game/by_language.h"
#include "game/popup_dialog.h"
#include "game/gfx_funcs.h"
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
#include "game/layout_part_pos.h"
#include "game/layout_funcs.h"
#include "game/layout_parts.h"
#include "game/menu_indicator_funcs.h"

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

#ifdef CCC_PORT
#include "game/vfpu_funcs.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#include "wide.h"
#endif

// On the PSP a returned struct is an output pointer. Other machines pass the two in different ways.
inline void Vfpu_Vec2Add(Point *out, const Point *a, const Point *b)
{
    Vec2Result sum = Vfpu_Vec2Add(a, b);
    out->x = sum.x;
    out->y = sum.y;
}
#else
extern "C" Point *Vfpu_Vec2Add(Point *, const Point *, const Point *);
#endif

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

extern "C" {
extern const TexColorVertex g_DialogDimQuad[4];
extern REF(const char) g_PopupDialogFont00Part;
extern REF(const char) g_PopupDialogFont01Part;
extern REF(const char) g_PopupDialogFont02Part;
extern REF(const char) g_PopupDialogFont03Part;
extern REF(const char) g_PopupDialogFont04Part;
extern REF(const char) g_PopupDialogFont05Part;
extern REF(const char) g_PopupDialogFont03Part2;
extern REF(const char) g_PopupDialogFont04Part2;
extern REF(const char) g_PopupDialogFont05Part2;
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
#ifdef CCC_PORT
    // The second line can be the wider one.
    if (Language_Get() == LANGUAGE_ENGLISH) {
        const int first = Text_Measure(t, g_DefaultTextSize, line);
        const int second = Text_Measure(t, g_DefaultTextSize, 1);
        return (first > second ? first : second) >> 1;
    }
#endif
    return Text_Measure(t, g_DefaultTextSize, line) >> 1;
}

static inline void DrawMessagesAndIcons(
    PopupDialog *popupDialog, Layout *layout, const LayoutColor &color, Point &pos0, Point &pos1, Point &size)
{
    Layout_DrawText(layout, (const Vec2 *)&pos0, (const Vec2 *)&size, popupDialog->messages[0], color.word, 16, 3);
    Layout_DrawText(layout, (const Vec2 *)&pos1, (const Vec2 *)((const Vec2 *)&g_LayoutTextScale),
        popupDialog->messages[1], color.word, 16, 3);
    if (popupDialog->icon1 != -1)
        Gfx_DrawSprite(pos0.x + 4.0f, pos0.y - 1.0f, 1.0f, 1.0f, 0.0f, color.word, 0, 0, popupDialog->icon1,
            popupDialog->layer, 15);
    if (popupDialog->icon2 != -1)
        Gfx_DrawSprite(pos1.x + 4.0f, pos1.y - 1.0f, 1.0f, 1.0f, 0.0f, color.word, 0, 0, popupDialog->icon2,
            popupDialog->layer, 15);
}

static inline void ColorChoices(PopupDialog *popupDialog, Two &color)
{
    if (popupDialog->choice == 0) {
        color.a = 0xFF48300D;
        color.b = 0xFFA3B33E;
    } else {
        color.a = 0xFFA3B33E;
        color.b = 0xFF48300D;
    }
}

static inline void DimScreen(PopupDialog *popupDialog, TexColorVertex *corners)
{
    memcpy(corners, g_DialogDimQuad, sizeof(g_DialogDimQuad));
    int alpha = (int)(popupDialog->fade * 102.0f);
    for (int i = 0; i < 4; i++) {
        unsigned char alphaByte = alpha;
        corners[i].color = alphaByte << 24;
    }
    Gfx_DrawPoly(corners, 0.0f, 0.0f, 0, 0, -1, popupDialog->layer, 9);
}

static inline void SetShift(Point &shift, float half)
{
    shift.X(-half);
    shift.Y(0.0f);
}

static inline void DrawFirstIcon(PopupDialog *popupDialog, Point &at, LayoutColor &color)
{
    if (popupDialog->icon1 != -1) {
        float x = at.x + 4.0f, y = at.y - 1.0f;
        Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, color.word, 0, 0, popupDialog->icon1, popupDialog->layer, 15);
    }
}

static inline float HalfOfSecondLine(PopupDialog *popupDialog)
{
    float half = Half(popupDialog->messages[1], -1);
    if (!popupDialog->messages[1])
        half = Half(popupDialog->messages[0], 1);
    return half;
}

static inline void MoveLeftOf(PopupDialog *popupDialog, Point &pos, float half)
{
    pos.x -= half;
    pos += *(const Point *)&popupDialog->offset;
}

static inline void DrawFrame(PopupDialog *popupDialog, Layout *layout)
{
    Layout_SetLayer(layout, popupDialog->layer);
    Layout_SetPriority(layout, 10);
    SetP(*(Point *)&popupDialog->layout.pos, *(const Point *)&popupDialog->offset);
    Layout_Draw(layout);
}

static inline void DrawIndicator(PopupDialog *popupDialog, Layout *layout, LayoutColor &color)
{
    color = Layout_GetPartColorNamed(layout, g_PopupDialogSharCsr00Part);
    SetAllPartColor(&popupDialog->indicator, color);
    MenuIndicator_Draw(&popupDialog->indicator);
#ifdef CCC_PORT
    MenuPointer_ReportPopup(&popupDialog->indicator);
#endif
}

extern "C" void PopupDialog_Draw(PopupDialog *popupDialog)
{
#ifdef CCC_PORT
    WidePlace popup(Wide_FindPopupPlace());
#endif
    if ((popupDialog->mode != 0 || (*(int *)&g_GameState) == 0) && popupDialog->mode != -1 && popupDialog->state != 0) {
        Layout *layout = &popupDialog->layout;
        if (popupDialog->mode != 0 && !popupDialog->hideDim) {
            TexColorVertex v[4];
            DimScreen(popupDialog, v);
        }
        DrawFrame(popupDialog, layout);
        LayoutColor color;
        DrawIndicator(popupDialog, layout, color);
        switch (popupDialog->mode) {
        case 1: {
            float half = Half(popupDialog->messages[0], -1);
            Point pos, off;
            const char *t = popupDialog->messages[0];
            off.Set(-half, 0.0f);
            Layout_DrawTextNamed(layout, g_PopupDialogFont00Part, &g_LayoutTextScale, popupDialog->messages[0],
                (const Vec2 *)&(pos = off + *(const Point *)&popupDialog->offset), 16, 3, -1, false);
            Point at(0.0f, 0.0f);
            LayoutColor color = Layout_GetPartColorNamed(layout, g_PopupDialogFont00Part);
            Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, g_PopupDialogFont00Part), (Vec2 *)&at);
            at.x -= half;
            at += *(const Point *)&popupDialog->offset;
            DrawFirstIcon(popupDialog, at, color);
            break;
        }
        case 0:
        case 2: {
            const char *firstPart = g_PopupDialogFont01Part, *n1 = g_PopupDialogFont02Part;
            float h0 = Half(popupDialog->messages[0], 0);
            float h1 = HalfOfSecondLine(popupDialog);
            Point p0(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, firstPart), (Vec2 *)&p0);
            LayoutColor color = Layout_GetPartColorNamed(layout, firstPart);
            Point p1(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, n1), (Vec2 *)&p1);
            p0.x -= h0;
            p1.x -= h1;
            p0 += *(const Point *)&popupDialog->offset;
            p1 += *(const Point *)&popupDialog->offset;
            Point sz(g_LayoutTextScale.x, p1.y - p0.y);
            DrawMessagesAndIcons(popupDialog, layout, color, p0, p1, sz);
            break;
        }
        case 3:
        case 4: {
            float half = Half(popupDialog->messages[0], -1);
            Point pos, off;
            const char *t = popupDialog->messages[0];
            off.Set(-half, 0.0f);
            Two col;
            Layout_DrawTextNamed(layout, g_PopupDialogFont03Part, &g_LayoutTextScale, popupDialog->messages[0],
                (const Vec2 *)&(pos = off + *(const Point *)&popupDialog->offset), 16, 3, -1, false);
            const char *ta = (const char *)Chunk_Find(popupDialog, 0);
            const char *tb = (const char *)Chunk_Find(popupDialog, 1);
            half = Half(tb, -1);
            ColorChoices(popupDialog, col);
            int al = 3;
            SetShift(off, half);
            Layout_DrawTextNamed(layout, g_PopupDialogFont04Part, &g_LayoutTextScale, ta,
                (const Vec2 *)&(pos = off + *(const Point *)&popupDialog->offset), 16, al, col.a, true);
            SetShift(off, half);
            Layout_DrawTextNamed(layout, g_PopupDialogFont05Part, &g_LayoutTextScale, tb,
                (const Vec2 *)&(pos = off + *(const Point *)&popupDialog->offset), 16, al, col.b, true);
            break;
        }
        case 5:
        case 6: {
            float h0 = Half(popupDialog->messages[0], 0);
            float h1 = HalfOfSecondLine(popupDialog);
            Point pos, off;
            Point p(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, g_PopupDialogFont03Part2), (Vec2 *)&p);
            Point p0(p);
            Point p1(p);
            p1.y += 18.0f;
            LayoutColor color = Layout_GetPartColorNamed(layout, g_PopupDialogFont03Part2);
            MoveLeftOf(popupDialog, p0, h0);
            Point sz(g_LayoutTextScale.x, g_LayoutTextScale.y);
            Layout_DrawText(layout, (const Vec2 *)&p0, (const Vec2 *)&sz, popupDialog->messages[0], color.word, 16, 3);
            MoveLeftOf(popupDialog, p1, h1);
            Layout_DrawText(layout, (const Vec2 *)&p1, (const Vec2 *)((const Vec2 *)&g_LayoutTextScale),
                popupDialog->messages[1], color.word, 16, 3);
            Two col;
            const char *ta = (const char *)Chunk_Find(popupDialog, 0);
            const char *tb = (const char *)Chunk_Find(popupDialog, 1);
            float half = Half(tb, -1);
            ColorChoices(popupDialog, col);
            int al = 3;
            SetShift(off, half);
            Layout_DrawTextNamed(layout, g_PopupDialogFont04Part2, &g_LayoutTextScale, ta,
                (const Vec2 *)&(pos = off + *(const Point *)&popupDialog->offset), 16, al, col.a, true);
            SetShift(off, half);
            Layout_DrawTextNamed(layout, g_PopupDialogFont05Part2, &g_LayoutTextScale, tb,
                (const Vec2 *)&(pos = off + *(const Point *)&popupDialog->offset), 16, al, col.b, true);
            break;
        }
        }
    }
}
