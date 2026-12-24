#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"
#include "game/option_menu_funcs.h"

extern "C" {
union Color {
    int word;
    unsigned char rgba[4];
};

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

extern const char *g_OptionBgParts[8], *g_OptionMenuShar32x3201Part, *g_OptionMenuOptCsr01Part,
    *g_OptionMenuOptCsr02Part;
extern const char s_shar_csr_00_3[1], s_opt_csr_l[1];
extern int g_LayoutHidden, g_SurfaceHidden;
void Layout_Update(void *);
void Layout_GetPartPos(void *, int, Pos2W *);
Pos2W Vfpu_Vec2Add(const Pos2W *, const Pos2W *);
void Layout_SetPartPos(void *, int, Pos2W *);
Color Layout_GetPartColor(void *, int);
void MenuIndicator_Update(Lay *);
void Layout_SetPartAlpha(void *, int, Color);
void Layout_SetAllPartOffsets(void *, Pos2W *);
void Layout_SetFlags(void *, int);
void Layout_ClearFlags(void *, int);
Color Layout_GetPartColorNamed(void *, const char *);
void Layout_SetPartColor(void *, int, Color);
}

inline void Tint(Lay *d, Color c)
{
    for (int i = 0; i < d->count; i++)
        Layout_SetPartAlpha(d, i, c);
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
    Layout_Update(l);
    Pos2W a(0.0f, 0.0f);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_OptionBgParts[0]), &a);
    const char *name = optionMenu->cursor[g_OptionBgParts];
    Pos2W b(0.0f, 0.0f);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)name), &b);
    Pos2W d(b.x, b.y - a.y);
    Pos2W e(0.0f, 0.0f);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_OptionMenuShar32x3201Part), &e);
    e = Add(e, d);
    Layout_SetPartPos(l, Layout_FindPart(l, (int)g_OptionMenuShar32x3201Part), &e);
    Pos2W f(0.0f, 0.0f);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)s_shar_csr_00_3), &f);
    f.y = b.y + 2.0f;
    Color c = Layout_GetPartColor(l, Layout_FindPart(l, (int)name));
    MenuIndicator_Update(&optionMenu->ind);
    optionMenu->ind.pos = f;
    Tint(&optionMenu->ind, c);
    int row = Min(6, optionMenu->cursor);
    Pos2W g(0.0f, 0.0f);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)s_opt_csr_l), &g);
    g.y += row * 21.0f;
    Layout_SetAllPartOffsets(&optionMenu->lB0, &g);
    if (optionMenu->cursor >= 7)
        Layout_SetFlags(&optionMenu->lB0, g_LayoutHidden);
    else
        Layout_ClearFlags(&optionMenu->lB0, g_LayoutHidden);
    Layout_Update(&optionMenu->lB0);
    Color k = Layout_GetPartColorNamed(l, s_opt_csr_l);
    for (int i = 0; i < optionMenu->lB0.count; i++)
        Layout_SetPartColor(&optionMenu->lB0, i, k);
    int n = optionMenu->bgmVolume;
    int i = 0;
    Surf *v = optionMenu->s430;
    do {
        v->flags |= g_SurfaceHidden;
        i++;
        v++;
    } while (i < 10);
    Pos2W h(0.0f, 0.0f);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_OptionMenuOptCsr01Part), &h);
    Color hc = Layout_GetPartColorNamed(l, g_OptionMenuOptCsr01Part);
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
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_OptionMenuOptCsr02Part), &g2);
    Color hd = Layout_GetPartColorNamed(l, g_OptionMenuOptCsr02Part);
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
