#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/scroll_bar_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/sg_funcs.h"
#include "game/selection_parts.h"
#include "game/text_funcs.h"
#include "game/layout_globals.h"
#include "game/text_globals.h"

extern "C" {
struct Info {
    int a, b, c, d, e;
    unsigned char f, g, h, i;

    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {}
};

struct Lay {
    char p[0x60];
};

struct Ind {
    char p[0x24];
    int count;
    char q[0x18];
    Pos2W pos;
};

struct Text {
    char head[0x30];
    char body[0x7D0];
};

struct Ent {
    int id;
    char p[0xC];
};

struct SgView {
    char p[0x50];
    Lay l0, l1, l2, l3, l4;
    char seq[0x10];
    int state;
    Info info;
    char q0[4];
    Ind ind;
    char q1[0x30];
    char fade[0x30];
    char scrollBar[0xA90];
    Text texts[4];
    char q2[0x800];
    Ent list[0xF];
    char q3[0xC];
    int entryCount;
    char q4[0x40];
    int mode;
    char q5[0xC];
    unsigned char profileReady;
};

extern const char s_select[1], D_089B9BF4[1], s_font_00_7[1], s_font_01_2[1];
extern const ScreenStateFunc Sg_UpdateOpen_method;
extern const ScreenStateFunc Sg_UpdateMain_method;
extern const ScreenStateFunc Sg_UpdateClose_method;
extern const char *g_SgSelect00Part, *g_SgCursol00Part, *g_SgFont00Part, *g_SgFrameParts[9],
    *g_SgProfileParts[10], *g_SgProfileFontParts[11], *g_SgProfileUnderParts[11], *g_SgProfileTitleParts[11];
extern int D_08A2E070, D_08A2E074;
extern Pos2W D_08A2E080, D_08A2E090;
void Layout_GetPartPos(void *, int, Pos2W *);
void Layout_SetPartPos(void *, int, Pos2W *);
LayoutColor Layout_GetPartColorNamed(void *, const char *);
void Layout_SetPartColor(void *, int, int);
void MenuIndicator_Draw(Ind *);
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_DrawText(void *, Pos2W *, Pos2W *, const char *, int, int, int);
void Layout_ClearFlags(void *, const char *);
void Layout_SetFlags(void *, const char *);
void Layout_SetPartColorNamed(void *, const char *, int);
Pos2W Vfpu_Vec2Add(const Pos2W *, const Pos2W *);
Pos2W Vfpu_Vec2Sub(const Pos2W *, const Pos2W *);
void Layout_DrawTextNamed(void *, const char *, Pos2W *, const char *, Pos2W *, int, int, int, int);
void Gfx_PushScissorRect(float, float, float, float, int, int);
void Gfx_PushScreenScissor(int, int);
void Layout_Draw(void *);
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline Pos2W Sub(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Sub(&a, &b);
    return r;
}

inline Info GetInfo(SgView *s)
{
    return s->info;
}

inline void SetCol(Ind *d, LayoutColor c)
{
    for (int i = 0; i < d->count; i++)
        Layout_SetPartColor(d, i, c.word);
}

inline void SetPos(Ind *d, const Pos2W &v)
{
    d->pos = v;
}

inline void Center(Pos2W &p, const char *t)
{
    int w = Text_Measure(t, (int)g_DefaultTextSize, -1);
    p.x -= w;
    p.x += g_DefaultTextSize;
}

void Sg_DrawProfile(SgView *screen)
{
    if (!GetInfo(screen).f)
        return;
    if (!Sg_IsState((ScreenState *)screen->seq, Sg_UpdateOpen_method) &&
        !Sg_IsState((ScreenState *)screen->seq, Sg_UpdateMain_method) &&
        !Sg_IsState((ScreenState *)screen->seq, Sg_UpdateClose_method))
        return;
    Info cur = screen->info;
    int n = screen->entryCount;
    int rows = n;
    if (rows >= 9)
        rows = 7;
    float off = rows * 10.0f;
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&screen->l0, Layout_FindPart(&screen->l0, (int)g_SgSelect00Part), &p);
        p.y -= off;
        p.y += cur.a * 21.0f;
        Layout_SetPartPos(&screen->l0, Layout_FindPart(&screen->l0, (int)g_SgSelect00Part), &p);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&screen->l0, Layout_FindPart(&screen->l0, (int)g_SgCursol00Part), &p);
        p.y -= g_DefaultTextSize * 0.5f;
        p.y -= off;
        p.y += cur.a * 21.0f;
        LayoutColor c = Layout_GetPartColorNamed(&screen->l0, g_SgCursol00Part);
        SetPos(&screen->ind, p);
        SetCol(&screen->ind, c);
        MenuIndicator_Draw(&screen->ind);
    }
    FadeRect_Draw((FadeRect *)screen->fade);
    Pos2W size(g_DefaultTextSize, g_DefaultTextSize);
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&screen->l0, Layout_FindPart(&screen->l0, (int)g_SgFont00Part), &p);
        p.y += g_DefaultTextSize * 0.5f;
        p.y -= off;
        LayoutColor c = Layout_GetPartColorNamed(&screen->l0, g_SgFont00Part);
        int sel = c.rgba[3] << 24 | 0x48300D;
        int norm = c.rgba[3] << 24 | 0xF0F0E1;
        for (unsigned int i = 0; i < 9; i++)
            Layout_ShowPartNamed(&screen->l0, g_SgFrameParts[i], 0);
        int row = 0;
        for (int i = 0; i < n; i++) {
            int id = screen->list[i].id;
            const char *t = (const char *)Sg_GetEntryLayout((Sg *)screen, id);
            if (t) {
                int col = norm;
                if (i == cur.a)
                    col = sel;
                Pos2W q;
                q.x = p.x;
                q.y = p.y;
                Center(q, t);
                Layout_DrawText(&screen->l0, &q, &size, t, col, 0, 3);
                Pos2W r(0.0f, 0.0f);
                Layout_GetPartPos(&screen->l0, Layout_FindPart(&screen->l0, (int)g_SgFrameParts[row]), &r);
                r.y -= off;
                r.y += row * 21.0f;
                Layout_SetPartPos(&screen->l0, Layout_FindPart(&screen->l0, (int)g_SgFrameParts[row]), &r);
                Layout_ShowPartNamed(&screen->l0, g_SgFrameParts[row], 1);
                p.y += 21.0f;
                row++;
            }
        }
    }
    for (unsigned int i = 0; i < 10; i++)
        Layout_ShowPartNamed(&screen->l3, g_SgProfileParts[i], 1);
    Layout_ClearFlags(&screen->l4, (const char *)g_LayoutHidden);
    if (screen->mode == 1) {
        LayoutColor c = Layout_GetPartColorNamed(&screen->l1, g_SgProfileFontParts[0]);
        if (c.rgba[3] && !cur.b) {
            for (unsigned int i = 0; i < 10; i++)
                Layout_ShowPartNamed(&screen->l3, g_SgProfileParts[i], 0);
            Layout_SetFlags(&screen->l4, (const char *)g_LayoutHidden);
        }
        for (unsigned int i = 0; i < 11; i++) {
            Pos2W r;
            if (cur.c == i) {
                const char *nm = g_SgProfileUnderParts[i];
                LayoutColor k = Layout_GetPartColorNamed(&screen->l1, nm);
                k.rgba[0] = 0xA7;
                k.rgba[1] = 0x46;
                k.rgba[2] = 0x1E;
                k.rgba[3] = (int)((k.rgba[3] / 153.0f) * 255.0f);
                Layout_SetPartColorNamed(&screen->l1, nm, k.word);
                Pos2W a(0.0f, 0.0f);
                Layout_GetPartPos(&screen->l1, Layout_FindPart(&screen->l1, (int)g_SgProfileTitleParts[i]), &a);
                Pos2W b(0.0f, 0.0f);
                Layout_GetPartPos(&screen->l1, Layout_FindPart(&screen->l1, (int)s_select), &b);
                Pos2W d(0.0f, 0.0f);
                Layout_GetPartPos(&screen->l1, Layout_FindPart(&screen->l1, (int)g_SgProfileTitleParts[0]), &d);
                r = Sub(Add(a, b), d);
                Layout_SetPartPos(&screen->l1, Layout_FindPart(&screen->l1, (int)s_select), &r);
            }
        }
        for (unsigned int i = 0; i < 11; i++) {
            int col = 0xFFF0FFFF;
            if (cur.c == i)
                col = 0xFF001D47;
            const char *nm = g_SgProfileFontParts[i];
            const char *t = D_089B9BF4;
            const char *g = (const char *)Sg_FindEntryText((int)screen, i);
            if (g)
                t = g;
            Pos2W p(0.0f, 0.0f);
            Pos2W un;
            Center(p, t);
            p.y += g_DefaultTextSize * 0.5f;
            Layout_DrawTextNamed(&screen->l1, nm, &size, t, &p, 16, 3, col, 1);
        }
        Info *in = &screen->info;
        if (!D_08A2E070) {
            D_08A2E070 = 1;
            D_08A2E080.x = 1.0f;
            D_08A2E080.y = 1.0f;
        }
        if (!D_08A2E074) {
            D_08A2E074 = 1;
            D_08A2E090.x = g_DefaultTextSize;
            D_08A2E090.y = g_DefaultTextSize;
        }
        const char *n1 = s_font_00_7;
        const char *n2 = s_font_01_2;
        Pos2W z(0.0f, 0.0f);
        switch (cur.e) {
        case 0:
            Layout_DrawTextNamed(&screen->l2, n1, &size, screen->texts[0].head, &z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = screen->texts[0].body;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&screen->l2, Layout_FindPart(&screen->l2, (int)n2), &p);
            p.y -= in->d * D_08A2E090.y;
            LayoutColor k = Layout_GetPartColorNamed(&screen->l2, n2);
            Text_DrawFormattedVec(
                (const Vec2 *)&p, (const Vec2 *)&D_08A2E080, (const Vec2 *)&D_08A2E090, body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor((ScrollBar *)screen->scrollBar, k.word);
            ScrollBar_Draw((ScrollBar *)screen->scrollBar);
            Gfx_PushScreenScissor(1, 14);
            break;
        case 1: {
            Layout_DrawTextNamed(&screen->l2, n1, &size, screen->texts[1].head, &z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = screen->texts[1].body;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&screen->l2, Layout_FindPart(&screen->l2, (int)n2), &p);
            p.y -= in->d * D_08A2E090.y;
            LayoutColor k = Layout_GetPartColorNamed(&screen->l2, n2);
            Text_DrawFormattedVec(
                (const Vec2 *)&p, (const Vec2 *)&D_08A2E080, (const Vec2 *)&D_08A2E090, body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor((ScrollBar *)screen->scrollBar, k.word);
            ScrollBar_Draw((ScrollBar *)screen->scrollBar);
            Gfx_PushScreenScissor(1, 14);
            break;
        }
        case 2: {
            Layout_DrawTextNamed(&screen->l2, n1, &size, screen->texts[2].head, &z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = screen->texts[2].body;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&screen->l2, Layout_FindPart(&screen->l2, (int)n2), &p);
            p.y -= in->d * D_08A2E090.y;
            LayoutColor k = Layout_GetPartColorNamed(&screen->l2, n2);
            Text_DrawFormattedVec(
                (const Vec2 *)&p, (const Vec2 *)&D_08A2E080, (const Vec2 *)&D_08A2E090, body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor((ScrollBar *)screen->scrollBar, k.word);
            ScrollBar_Draw((ScrollBar *)screen->scrollBar);
            Gfx_PushScreenScissor(1, 14);
            break;
        }
        case 3: {
            Layout_DrawTextNamed(&screen->l2, n1, &size, screen->texts[3].head, &z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = screen->texts[3].body;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&screen->l2, Layout_FindPart(&screen->l2, (int)n2), &p);
            p.y -= in->d * D_08A2E090.y;
            LayoutColor k = Layout_GetPartColorNamed(&screen->l2, n2);
            Text_DrawFormattedVec(
                (const Vec2 *)&p, (const Vec2 *)&D_08A2E080, (const Vec2 *)&D_08A2E090, body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor((ScrollBar *)screen->scrollBar, k.word);
            ScrollBar_Draw((ScrollBar *)screen->scrollBar);
            Gfx_PushScreenScissor(1, 14);
            break;
        }
        }
    }
    Layout_Draw(&screen->l2);
    Layout_Draw(&screen->l1);
    Layout_Draw(&screen->l0);
    if (screen->mode == 1) {
        Layout_Draw(&screen->l3);
        Sg_PositionProfileIcons((Sg *)screen);
        if (screen->profileReady)
            Layout_Draw(&screen->l4);
    }
}
