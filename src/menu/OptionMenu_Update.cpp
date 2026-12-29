#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"
#include "game/option_menu_funcs.h"
#include "game/layout_globals.h"
#include "game/option_menu_globals.h"
#include "game/surface_globals.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"

extern "C" {
struct Surf {
    Pos2W pos;
    char p[0x10];
    int color;
    char q[0x10];
    int flags;
    char r[0x18];
};

struct Lay {
    char p[0x24];
    int count;
    char q[0x18];
    Pos2W pos;
    char r[0x10];
};

struct Flag {
    unsigned char a, b;
};

struct OptionMenu {
    char p[0x50];
    Lay l50, lB0;
    Surf s110[10], s430[10];
    char q[0xA0];
    Lay ind;
    char r[0xC];
    char seq[0x14];
    Flag params;
    char t[0xA];
    int bgmVolume, voiceVolume, f884, f888, f88C, cursor;
};

extern const char *g_OptionBgParts[8], *g_OptionMenuShar32x3201Part;
extern const char s_shar_csr_00_3[1], s_opt_csr_l[1];
Pos2W Vfpu_Vec2Add(const Pos2W *, const Pos2W *);
}

inline void Tint(Lay *d, LayoutColor c)
{
    for (int i = 0; i < d->count; i++)
        Layout_SetPartAlpha((Layout *)d, i, c);
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline int Fade(int c, int k)
{
    return ((k >> 24) & 0xFF) << 24 | ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF);
}

extern "C" void OptionMenu_Update(OptionMenu *optionMenu)
{
    OptionMenu_CallState(optionMenu->seq, optionMenu);
    Lay *l = &optionMenu->l50;
    Layout_Update((Layout *)l);
    Pos2W a(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart(l, (int)g_OptionBgParts[0]), (Vec2 *)&a);
    const char *name = optionMenu->cursor[g_OptionBgParts];
    Pos2W b(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart(l, (int)name), (Vec2 *)&b);
    Pos2W d(b.x, b.y - a.y);
    Pos2W e(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart(l, (int)g_OptionMenuShar32x3201Part), (Vec2 *)&e);
    e = Add(e, d);
    Layout_SetPartPos((Layout *)l, Layout_FindPart(l, (int)g_OptionMenuShar32x3201Part), (const Vec2 *)&e);
    Pos2W f(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart(l, (int)s_shar_csr_00_3), (Vec2 *)&f);
    f.y = b.y + 2.0f;
    LayoutColor c = Layout_GetPartColor((Layout *)l, Layout_FindPart(l, (int)name));
    MenuIndicator_Update((Layout *)&optionMenu->ind);
    optionMenu->ind.pos = f;
    Tint(&optionMenu->ind, c);
    int row = Min(6, optionMenu->cursor);
    Pos2W g(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart(l, (int)s_opt_csr_l), (Vec2 *)&g);
    g.y += row * 21.0f;
    Layout_SetAllPartOffsets((Layout *)&optionMenu->lB0, (const Vec2 *)&g);
    if (optionMenu->cursor >= 7)
        Layout_SetFlags((Layout *)&optionMenu->lB0, g_LayoutHidden);
    else
        Layout_ClearFlags((Layout *)&optionMenu->lB0, g_LayoutHidden);
    Layout_Update((Layout *)&optionMenu->lB0);
    LayoutColor k = Layout_GetPartColorNamed((Layout *)l, s_opt_csr_l);
    for (int i = 0; i < optionMenu->lB0.count; i++)
        Layout_SetPartColor((Layout *)&optionMenu->lB0, i, k);
    int n = optionMenu->bgmVolume;
    int i = 0;
    Surf *v = optionMenu->s430;
    do {
        v->flags |= g_SurfaceHidden;
        i++;
        v++;
    } while (i < 10);
    Pos2W h(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart(l, (int)g_OptionMenuOptCsr01Part), (Vec2 *)&h);
    LayoutColor hc = Layout_GetPartColorNamed((Layout *)l, g_OptionMenuOptCsr01Part);
    for (int i = 0; i < n; i++) {
        Surf *v = &optionMenu->s430[i];
        v->flags &= ~g_SurfaceHidden;
        v->color = Fade(v->color, hc.word);
        v->pos = h;
        h.x += 11.0f;
    }
    n = optionMenu->voiceVolume;
    {
        int i = 0;
        Surf *v = optionMenu->s110;
        do {
            v->flags |= g_SurfaceHidden;
            i++;
            v++;
        } while (i < 10);
    }
    Pos2W g2(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart(l, (int)g_OptionMenuOptCsr02Part), (Vec2 *)&g2);
    LayoutColor hd = Layout_GetPartColorNamed((Layout *)l, g_OptionMenuOptCsr02Part);
    for (int i = 0; i < n; i++) {
        Surf *v = &optionMenu->s110[i];
        v->flags &= ~g_SurfaceHidden;
        v->color = Fade(v->color, hd.word);
        v->pos = g2;
        g2.x += 11.0f;
    }
    Flag *ff = &optionMenu->params;
    if (ff->b == 1)
        OptionMenu_Close();
}
