#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/part_id.h"
#include "game/surface_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/layout_globals.h"
#include "game/surface_globals.h"

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;

    Color() {}

    Color(int c) { v = c; }
};

struct Surface {
    char p[0x20];
    Color col;
    int layer, priority, image, f30, flags, enabled;
    char q[0x14];

    void SetRes(int r) { Surface_SetResource(this, r); }

    void SetFirst(int i)
    {
        if (i == 0)
            Surface_SetResource(this, 0x13D006F);
        else
            Surface_SetResource(this, 0x13D0070);
    }

    void Init()
    {
        priority = 14;
        enabled = 1;
        flags |= g_SurfaceHidden;
    }

    void SetAlphaI(int a)
    {
        int v = col.v;
        col.v = ((a & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }
};

struct Sel {
    int a, b, c;
    bool d, e;

    Sel(const Sel &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {}
};

struct State {
    char p[0x14];
    Sel sel;
    char q[0xC];
};

extern "C" {
void Layout_Setup(Layout *, int, int, int, unsigned char, unsigned char);
void Layout_SetFlags(Layout *, int);
extern const PartId D_089B6C50[1], D_089B6C80[4], D_089B6CAC[1], D_089B6D94[16];
extern const char *g_InfoMatrixOpenParts[6];
extern const int g_InfoMatrixNumberImages[8];
extern const ScreenStateFunc InfoMatrix_UpdateMain_method;
int Layout_SetPartNamed(Layout *, const char *, int);
int Layout_ClearPartImageNamed(Layout *, const char *);
void Layout_SetLayer(Layout *, int);
void Layout_OverridePartColor(Layout *, int, int);
void Layout_SetAllPartOffsets(Layout *, const Pos2 *);
}

struct Ind : Layout {
    void SetC(Color c)
    {
        for (int i = 0; i < partCount; i++)
            Layout_OverridePartColor(this, i, c.v);
    }

    void Setup(Color c, const Pos2 &p)
    {
        MenuIndicator_Init(this);
        SetC(c);
        Layout_SetAllPartOffsets(this, &p);
    }

    void SetPos(float x, float y)
    {
        Pos2 p(x, y);
        Layout_SetAllPartOffsets(this, &p);
    }

    void Fill(Color c) { SetC(c); }
};

struct Group {
    char p[0x810];
};

struct InfoMatrixView {
    char p[0x50];
    Layout l50, lB0, l110, l170;
    Surface s1D0[8], s450[8], s6D0[5], s860[8], sAE0[13], sEF0[3], sFE0[3], s10D0, s1120[3];
    State st;
    Ind i1240, i12A0;
    int openStep;
    char r[8];
    int charaPanelState, openedFromGame;
    char t[0xE28];
    Group g[8];
    char w[0x98];
    int startChara;
};

void InfoMatrix_UpdateOpen(InfoMatrixView *matrix)
{
    Layout_Setup(&matrix->l50, 0x41F, 0x420, 0x13D, 0, true);
    Layout_SetFlags(&matrix->l50, g_LayoutHidden);
    for (int i = 0; i < sizeof(D_089B6C50) / sizeof(D_089B6C50[0]); i++)
        Layout_SetPartNamed(&matrix->l50, D_089B6C50[i].name, D_089B6C50[i].id);
    Layout_Setup(&matrix->lB0, 0x420, 0x421, 0x13D, 0, true);
    Layout_SetFlags(&matrix->lB0, g_LayoutHidden);
    for (int i = 0; i < sizeof(D_089B6C80) / sizeof(D_089B6C80[0]); i++)
        Layout_SetPartNamed(&matrix->lB0, D_089B6C80[i].name, D_089B6C80[i].id);
    for (int i = 0; i < sizeof(g_InfoMatrixOpenParts) / sizeof(g_InfoMatrixOpenParts[0]); i++)
        Layout_ClearPartImageNamed(&matrix->lB0, g_InfoMatrixOpenParts[i]);
    Layout_Setup(&matrix->l110, 0x421, 0x422, 0x13D, 0, true);
    Layout_SetFlags(&matrix->l110, g_LayoutHidden);
    for (int i = 0; i < sizeof(D_089B6CAC) / sizeof(D_089B6CAC[0]); i++)
        Layout_SetPartNamed(&matrix->l110, D_089B6CAC[i].name, D_089B6CAC[i].id);
    Layout_Setup(&matrix->l170, 0x422, 0x423, 0x13D, 0, true);
    Layout_SetFlags(&matrix->l170, g_LayoutHidden);
    Layout_SetLayer(&matrix->l170, 1);
    for (int i = 0; i < sizeof(D_089B6D94) / sizeof(D_089B6D94[0]); i++)
        Layout_SetPartNamed(&matrix->l170, D_089B6D94[i].name, D_089B6D94[i].id);
    Pos2 p;
    Color c;
    MenuIndicator_Init(&matrix->i1240);
    c.v = 0;
    matrix->i1240.SetC(c);
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_SetAllPartOffsets(&matrix->i1240, &p);
    MenuIndicator_Init(&matrix->i12A0);
    matrix->i12A0.SetC(c);
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_SetAllPartOffsets(&matrix->i12A0, &p);
    for (int i = 0; i < 8; i++) {
        matrix->s1D0[i].Init();
        if (i == 0)
            matrix->s1D0[i].SetRes(0x13D006F);
        else
            matrix->s1D0[i].SetRes(0x13D0070);
    }
    for (int i = 0; i < 8; i++) {
        Surface *surface = &matrix->s450[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, -1);
    }
    for (int i = 0; i < sizeof(g_InfoMatrixNumberImages) / sizeof(g_InfoMatrixNumberImages[0]); i++)
        Surface_SetResource(&matrix->s450[i], g_InfoMatrixNumberImages[i]);
    for (int i = 0; i < 5; i++) {
        Surface *surface = &matrix->s6D0[i];
        surface->priority = 14;
        surface->enabled = 1;
        Surface_SetResource(surface, 0x134004B);
    }
    for (int i = 0; i < 8; i++) {
        Surface *surface = &matrix->s860[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, 0x13D007E);
    }
    for (int i = 0; i < 13; i++) {
        Surface *surface = &matrix->sAE0[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, 0x13D007E);
    }
    for (int i = 0; i < 3; i++) {
        Surface *surface = &matrix->sEF0[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, 0x13D007E);
    }
    for (int i = 0; i < 3; i++) {
        Surface *surface = &matrix->sFE0[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, 0x13D007D);
    }
    matrix->s10D0.priority = 14;
    matrix->s10D0.enabled = 1;
    Surface_SetResource(&matrix->s10D0, 0x13D0019);
    matrix->s10D0.SetAlphaI(0);
    matrix->s10D0.flags &= ~g_SurfaceHidden;
    for (int i = 0; i < 3; i++) {
        Surface *surface = &matrix->s1120[i];
        surface->priority = 13;
        surface->enabled = 1;
        Surface_SetResource(surface, -1);
        surface->SetAlphaI(0);
    }
    if (matrix->openedFromGame == 0) {
        matrix->openStep = 1;
        InfoMatrix_SelectChara((InfoMatrix *)matrix, 0);
        InfoMatrix_UpdateLevel((InfoMatrix *)matrix);
        matrix->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel((InfoMatrix *)matrix);
    } else {
        matrix->openStep = 2;
        Sel sel = matrix->st.sel;
        if (InfoMatPop_IndexToId(matrix->startChara) != -1) {
            InfoMatrix_SelectChara((InfoMatrix *)matrix, (void *)matrix->startChara);
            sel.a = matrix->startChara;
        } else
            InfoMatrix_SelectChara((InfoMatrix *)matrix, 0);
        sel.e = true;
        InfoMatrix_SetParam(&matrix->st, (const InfoMatrixParams *)&sel);
        InfoMatrix_UpdateLevel((InfoMatrix *)matrix);
    }
    for (int i = 0; i < 8; i++) {
        void *d = (void *)InfoMatrix_GetRules(InfoMatPop_IdToIndex(InfoMatPop_IndexToId(i)));
        if (d)
            InfoMatrix_InitGroups((MenuGroups *)&matrix->g[i], i, (const MenuGroupData *)d);
    }
    InfoMatrix_SetState((ScreenState *)&matrix->st, InfoMatrix_UpdateMain_method, 0);
}
