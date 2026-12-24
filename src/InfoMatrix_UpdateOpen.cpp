#include "game/layout.h"

extern "C" { extern unsigned int g_SurfaceHidden; void Surface_SetResource(void *, int); }
struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
union Color { struct { unsigned char r, g, b, a; }; int v; Color() {} Color(int c) { v = c; } };
struct Surface { char p[0x20]; Color col; int f24, f28, f2C, f30, f34, f38; char q[0x14];
    void SetRes(int r) { Surface_SetResource(this, r); }
    void SetFirst(int i) { if (i == 0) Surface_SetResource(this, 0x13D006F); else Surface_SetResource(this, 0x13D0070); }
    void Init() { f28 = 14; f38 = 1; f34 |= g_SurfaceHidden; }
    void SetAlphaI(int a) { int v = col.v; col.v = ((a & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF); } };

struct Part { const char *name; int id; };
struct Sel { int a, b, c; bool d, e; Sel(const Sel &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {} };
struct State { char p[0x14]; Sel sel; char q[0xC]; };
extern "C" {
void Layout_Setup(Layout *, int, int, int, int, bool);
extern int g_LayoutHidden;
extern unsigned int g_SurfaceHidden;
void Layout_SetFlags(Layout *, int);
extern const Part D_089B6C50[1], D_089B6C80[4], D_089B6CAC[1], D_089B6D94[16];
extern const char *g_InfoMatrixOpenParts[6];
extern const int g_InfoMatrixNumberImages[8];
extern const char InfoMatrix_UpdateMain_method[1];
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ClearPartImageNamed(Layout *, const char *);
void Layout_SetLayer(Layout *, int);
void MenuIndicator_Init(void *);
void Layout_OverridePartColor(Layout *, int, int);
void Layout_SetAllPartOffsets(Layout *, const P2 *);
void Surface_SetResource(void *, int);
void InfoMatrix_UpdateCharaPanel(void *);
void InfoMatrix_SelectChara(void *, int);
void InfoMatrix_UpdateLevel(void *);
int InfoMatPop_IndexToId(int);
int InfoMatPop_IdToIndex(int);
void *InfoMatrix_GetRules(int);
void InfoMatrix_InitGroups(void *, int, void *);
void InfoMatrix_SetParam(void *, const Sel *);
void InfoMatrix_SetState(void *, const char *, int);
}
struct Ind : Layout {
    void SetC(Color c) { for (int i = 0; i < partCount; i++) Layout_OverridePartColor(this, i, c.v); }
    void Setup(Color c, const P2 &p) { MenuIndicator_Init(this); SetC(c); Layout_SetAllPartOffsets(this, &p); }
    void SetPos(float x, float y) { P2 p(x, y); Layout_SetAllPartOffsets(this, &p); }
    void Fill(Color c) { SetC(c); } };
struct Group { char p[0x810]; };
struct S { char p[0x50]; Layout l50, lB0, l110, l170; Surface s1D0[8], s450[8], s6D0[5], s860[8], sAE0[13], sEF0[3], sFE0[3], s10D0, s1120[3]; State st; Ind i1240, i12A0; int f1300; char r[8]; int f130C, f1310; char t[0xE28]; Group g[8]; char w[0x98]; int f6254; };
extern "C" void InfoMatrix_UpdateOpen(S *s)
{
    Layout_Setup(&s->l50, 0x41F, 0x420, 0x13D, 0, true);
    Layout_SetFlags(&s->l50, g_LayoutHidden);
    for (int i = 0; i < sizeof(D_089B6C50) / sizeof(D_089B6C50[0]); i++)
        Layout_SetPartNamed(&s->l50, D_089B6C50[i].name, D_089B6C50[i].id);
    Layout_Setup(&s->lB0, 0x420, 0x421, 0x13D, 0, true);
    Layout_SetFlags(&s->lB0, g_LayoutHidden);
    for (int i = 0; i < sizeof(D_089B6C80) / sizeof(D_089B6C80[0]); i++)
        Layout_SetPartNamed(&s->lB0, D_089B6C80[i].name, D_089B6C80[i].id);
    for (int i = 0; i < sizeof(g_InfoMatrixOpenParts) / sizeof(g_InfoMatrixOpenParts[0]); i++)
        Layout_ClearPartImageNamed(&s->lB0, g_InfoMatrixOpenParts[i]);
    Layout_Setup(&s->l110, 0x421, 0x422, 0x13D, 0, true);
    Layout_SetFlags(&s->l110, g_LayoutHidden);
    for (int i = 0; i < sizeof(D_089B6CAC) / sizeof(D_089B6CAC[0]); i++)
        Layout_SetPartNamed(&s->l110, D_089B6CAC[i].name, D_089B6CAC[i].id);
    Layout_Setup(&s->l170, 0x422, 0x423, 0x13D, 0, true);
    Layout_SetFlags(&s->l170, g_LayoutHidden);
    Layout_SetLayer(&s->l170, 1);
    for (int i = 0; i < sizeof(D_089B6D94) / sizeof(D_089B6D94[0]); i++)
        Layout_SetPartNamed(&s->l170, D_089B6D94[i].name, D_089B6D94[i].id);
    P2 p;
    Color c;
    MenuIndicator_Init(&s->i1240);
    c.v = 0;
    s->i1240.SetC(c);
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_SetAllPartOffsets(&s->i1240, &p);
    MenuIndicator_Init(&s->i12A0);
    s->i12A0.SetC(c);
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_SetAllPartOffsets(&s->i12A0, &p);
    for (int i = 0; i < 8; i++) {
        s->s1D0[i].Init();
        if (i == 0)
            s->s1D0[i].SetRes(0x13D006F);
        else
            s->s1D0[i].SetRes(0x13D0070);
    }
    for (int i = 0; i < 8; i++) {
        Surface *f = &s->s450[i];
        f->f28 = 14;
        f->f38 = 1;
        f->f34 |= g_SurfaceHidden;
        Surface_SetResource(f, -1);
    }
    for (int i = 0; i < sizeof(g_InfoMatrixNumberImages) / sizeof(g_InfoMatrixNumberImages[0]); i++)
        Surface_SetResource(&s->s450[i], g_InfoMatrixNumberImages[i]);
    for (int i = 0; i < 5; i++) {
        Surface *f = &s->s6D0[i];
        f->f28 = 14;
        f->f38 = 1;
        Surface_SetResource(f, 0x134004B);
    }
    for (int i = 0; i < 8; i++) {
        Surface *f = &s->s860[i];
        f->f28 = 14;
        f->f38 = 1;
        f->f34 |= g_SurfaceHidden;
        Surface_SetResource(f, 0x13D007E);
    }
    for (int i = 0; i < 13; i++) {
        Surface *f = &s->sAE0[i];
        f->f28 = 14;
        f->f38 = 1;
        f->f34 |= g_SurfaceHidden;
        Surface_SetResource(f, 0x13D007E);
    }
    for (int i = 0; i < 3; i++) {
        Surface *f = &s->sEF0[i];
        f->f28 = 14;
        f->f38 = 1;
        f->f34 |= g_SurfaceHidden;
        Surface_SetResource(f, 0x13D007E);
    }
    for (int i = 0; i < 3; i++) {
        Surface *f = &s->sFE0[i];
        f->f28 = 14;
        f->f38 = 1;
        f->f34 |= g_SurfaceHidden;
        Surface_SetResource(f, 0x13D007D);
    }
    s->s10D0.f28 = 14;
    s->s10D0.f38 = 1;
    Surface_SetResource(&s->s10D0, 0x13D0019);
    s->s10D0.SetAlphaI(0);
    s->s10D0.f34 &= ~g_SurfaceHidden;
    for (int i = 0; i < 3; i++) {
        Surface *f = &s->s1120[i];
        f->f28 = 13;
        f->f38 = 1;
        Surface_SetResource(f, -1);
        f->SetAlphaI(0);
    }
    if (s->f1310 == 0) {
        s->f1300 = 1;
        InfoMatrix_SelectChara(s, 0);
        InfoMatrix_UpdateLevel(s);
        s->f130C = 3;
        InfoMatrix_UpdateCharaPanel(s);
    } else {
        s->f1300 = 2;
        Sel sel = s->st.sel;
        if (InfoMatPop_IndexToId(s->f6254) != -1) {
            InfoMatrix_SelectChara(s, s->f6254);
            sel.a = s->f6254;
        } else
            InfoMatrix_SelectChara(s, 0);
        sel.e = true;
        InfoMatrix_SetParam(&s->st, &sel);
        InfoMatrix_UpdateLevel(s);
    }
    for (int i = 0; i < 8; i++) {
        void *d = InfoMatrix_GetRules(InfoMatPop_IdToIndex(InfoMatPop_IndexToId(i)));
        if (d)
            InfoMatrix_InitGroups(&s->g[i], i, d);
    }
    InfoMatrix_SetState(&s->st, InfoMatrix_UpdateMain_method, 0);
}
