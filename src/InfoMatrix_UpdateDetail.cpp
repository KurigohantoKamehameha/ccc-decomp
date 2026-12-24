#include "game/layout.h"
#include "game/panel_surface.h"
struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
union Color { struct { unsigned char r, g, b, a; }; int v; Color() {} Color(int c) { v = c; } };

struct Bar { char p[0x98]; };
struct Sel { int a, b, c; bool d, e; Sel(const Sel &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {} };
struct State { char p[0x10]; int st; Sel sel; char q[0xC]; };
extern "C" {
extern int g_LayoutHidden, D_08A2D920, D_08A2D940; extern P2 D_08A2D930, D_08A2D950; extern const float g_DefaultTextSize; extern const char *g_InfoMatrixDetailSharCsr01Part, *g_InfoMatrixDetailSharCsr02Part; extern const char s_mtx_b01[1];
void InfoMatrix_SetPhase(State *, int); void InfoMatrix_SetParam(State *, const Sel *); void Layout_ClearFlags(Layout *, int); void Layout_SetFlags(Layout *, int); void Layout_PlayMotion(Layout *, int, bool, int); int Layout_IsMotionStop(Layout *); int Layout_SetPartNamed(Layout *, const char *, int);
void Layout_OverridePartColor(Layout *, int, Color); void Layout_SetAllPartOffsets(Layout *, const P2 *); int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, P2 *); Color Layout_GetPartColorNamed(Layout *, const char *);
int MenuInput_IsCirclePressed(int); int MenuInput_IsCrossPressed(bool); int InfoMatrix_CheckRule(void *, int, int); int TextField_CalcHeight(int, int); void ScrollBar_SetupEx(Bar *, float, float, int, int, float, int, int); void ScrollBar_SetPos(Bar *, const P2 *); void ScrollBar_SetAdditive(Bar *); void Se_Play(int); int MenuInput_SelectLeftRightShoulder(int *, int, int, int, int); int MenuInput_SelectUpDown(int *, int, int, bool); void Surface_SetResource(void *, int); void InfoMatrixGroups_MarkSeen(void *); void ScrollBar_ScrollUp(Bar *, int); void ScrollBar_ScrollDown(Bar *, int);
}
struct Ind : Layout {
    void SetC(Color c) { for (int i = 0; i < partCount; i++) Layout_OverridePartColor(this, i, c); } void Fill(Color c) { SetC(c); } };
struct S { char p[0x50]; Layout l50, lB0, l110, l170; char p1D0[0x500]; Surface s6D0[5]; char p860[0x9B0]; State st; Ind i1240, i12A0; int f1300, f1304, f1308, f130C, f1310; char p1314[0xC]; char f1320[0x5EC]; char f190C[0x20]; char f192C[0x4894]; Bar f61C0; bool f6258; int Txt(int k, const Sel *t); };
extern "C" { void InfoMatrix_PlayPanelMotion(S *, int); int InfoMatrixEx_IsMotionStop(S *, int); int InfoMatrix_GetText(S *, int, int, int); void InfoMatrix_UpdateCharaPanel(S *); void InfoMatrix_SetTabImages(S *); void InfoMatrixEx_UpdateIcons(S *); int InfoMatrix_GetCurrentText(S *); }
inline int Txt(S *s, int k, const Sel *t) { return InfoMatrix_GetText(s, k, s->f1304, t->c); }
inline int S::Txt(int k, const Sel *t) { return InfoMatrix_GetText(this, k, f1304, t->c); }
extern "C" void InfoMatrix_UpdateDetail(S *s) {
    switch (s->st.st) {
    case 0: {
        Sel h = s->st.sel;
        State *t = &s->st;
        if (!h.e) {
            InfoMatrix_SetPhase(t, 2);
        } else {
            Layout_ClearFlags(&s->lB0, g_LayoutHidden);
            Layout_ClearFlags(&s->l110, g_LayoutHidden);
            h.e = false;
            InfoMatrix_SetParam(t, &h);
            InfoMatrix_PlayPanelMotion(s, 0);
            InfoMatrix_SetPhase(t, 1);
        }
        break;
    }
    case 1:
        if (InfoMatrixEx_IsMotionStop(s, 0)) {
            s->f130C = 4;
            InfoMatrix_SetPhase(&s->st, 2);
        }
        break;
    case 2: {
        if (s->f6258 == true) {
            if (s->f1304 == 0) {
                if (InfoMatrixEx_IsMotionStop(s, 5)) s->f6258 = false;
            }
            else if (s->f1304 == 1) {
                if (InfoMatrixEx_IsMotionStop(s, 10)) s->f6258 = false;
            }
            else if (s->f1304 == 2) {
                if (InfoMatrixEx_IsMotionStop(s, 10)) s->f6258 = false;
            }
            else if (s->f1304 == 3) {
                if (InfoMatrixEx_IsMotionStop(s, 11)) s->f6258 = false;
            }
        } else if (MenuInput_IsCirclePressed(-1)) {
            int se = 7;
            void *obj = s->f190C;
            if (obj) {
                if (s->f1308 == 0) {
                    if (s->f1304 != 0) {
                        bool ok = false;
                        Sel *g = &s->st.sel;
                        int k = g->a;
                        switch (s->f1304) {
                        case 1:
                            switch (g->c) {
                            case 0: if (InfoMatrix_CheckRule(s->f1320, 6, k) || InfoMatrix_CheckRule(s->f1320, 7, k)) ok = true; break;
                            case 1: if (InfoMatrix_CheckRule(s->f1320, 8, k) || InfoMatrix_CheckRule(s->f1320, 9, k)) ok = true; break;
                            case 2: if (InfoMatrix_CheckRule(s->f1320, 10, k) || InfoMatrix_CheckRule(s->f1320, 11, k)) ok = true; break;
                            }
                            break;
                        case 2:
                            switch (g->c) {
                            case 0: if (InfoMatrix_CheckRule(s->f1320, 0x15, k)) ok = true; if (InfoMatrix_CheckRule(s->f1320, 0x16, k)) ok = true; break;
                            case 1: if (InfoMatrix_CheckRule(s->f1320, 0x17, k)) ok = true; if (InfoMatrix_CheckRule(s->f1320, 0x18, k)) ok = true; break;
                            case 2: if (InfoMatrix_CheckRule(s->f1320, 0x19, k)) ok = true; if (InfoMatrix_CheckRule(s->f1320, 0x1A, k)) ok = true; break;
                            }
                            break;
                        case 3:
                            switch (g->c) {
                            case 0: if (InfoMatrix_CheckRule(s->f1320, 12, k) || InfoMatrix_CheckRule(s->f1320, 13, k)) ok = true; break;
                            case 1: if (InfoMatrix_CheckRule(s->f1320, 14, k) || InfoMatrix_CheckRule(s->f1320, 15, k)) ok = true; break;
                            }
                            break;
                        }
                        if (ok) {
                            s->f1308 = 1;
                            InfoMatrix_SetPhase(&s->st, 5);
                            se = 0x2C;
                            const Sel *t = g; if (!D_08A2D920) { D_08A2D920 = 1; D_08A2D930.x = g_DefaultTextSize; D_08A2D930.y = g_DefaultTextSize + 12.0f; } int h1 = TextField_CalcHeight(InfoMatrix_GetText(s, k, s->f1304, t->c), 28);
                            ScrollBar_SetupEx(&s->f61C0, 177.0f, h1 * D_08A2D930.y, 0xFFBEB450, 0xFF323232, h1 - 7, 1, 8);
                            P2 pos(452.0f, 58.0f);
                            ScrollBar_SetPos(&s->f61C0, &pos);
                            ScrollBar_SetAdditive(&s->f61C0);
                        }
                        Se_Play(se);
                    }
                }
            }
        } else {
            if (MenuInput_IsCrossPressed(1)) {
            InfoMatrix_SetPhase(&s->st, 3);
        } else {
            InfoMatrix_UpdateCharaPanel(s);
            if (s->f1308 == 0) {
                int mv = 0;
                if (!s->f6258) mv = MenuInput_SelectLeftRightShoulder(&s->f1304, 3, 0, 1, 0);
                if (mv) {
                    Se_Play(15);
                    Sel h = s->st.sel;
                    h.b = 0;
                    h.c = 0;
                    InfoMatrix_SetTabImages(s);
                    if (s->f1304 == 0) {
                        InfoMatrix_PlayPanelMotion(s, 5);
                        s->f6258 = true;
                    }
                    else if (s->f1304 == 1) {
                        InfoMatrix_PlayPanelMotion(s, 10);
                        s->f6258 = true;
                    }
                    else if (s->f1304 == 2) {
                        InfoMatrix_PlayPanelMotion(s, 10);
                        s->f6258 = true;
                    }
                    else if (s->f1304 == 3) {
                        InfoMatrix_PlayPanelMotion(s, 11);
                        s->f6258 = true;
                    }
                    InfoMatrix_SetParam(&s->st, &h);
                }
                if (s->f1304 != 0) {
                    const char *nm = g_InfoMatrixDetailSharCsr02Part;
                    int cnt = 2;
                    if (s->f1304 == 3) {
                        nm = g_InfoMatrixDetailSharCsr01Part;
                        cnt = 1;
                    }
                    Sel h = s->st.sel;
                    if (MenuInput_SelectUpDown(&h.c, cnt, 0, true)) {
                        if (!D_08A2D940) { D_08A2D940 = 1; D_08A2D950.x = g_DefaultTextSize; D_08A2D950.y = g_DefaultTextSize + 12.0f; }
                        int h1 = TextField_CalcHeight(InfoMatrix_GetText(s, h.a, s->f1304, h.c), 28);
                            ScrollBar_SetupEx(&s->f61C0, 177.0f, h1 * D_08A2D950.y, 0xFFBEB450, 0xFF323232, h1 - 7, 1, 8);
                            P2 pos(452.0f, 58.0f);
                            ScrollBar_SetPos(&s->f61C0, &pos);
                            ScrollBar_SetAdditive(&s->f61C0);
                    }
                    Color c = Layout_GetPartColorNamed(&s->lB0, nm);
                    s->i12A0.SetC(c);
                    P2 p(0.0f, 0.0f);
                    Layout_GetPartPos(&s->lB0, Layout_FindPart(&s->lB0, nm), &p);
                    Layout_SetAllPartOffsets(&s->i12A0, &p);
                    InfoMatrix_SetParam(&s->st, &h);
                }
            }
        }
        }
        for (int i = 0; i < 5; i++) Surface_SetResource(&s->s6D0[i], -1);
        if (s->f1304 == 0) InfoMatrixEx_UpdateIcons(s);
        break;
    }
    case 3: {
        State *t = &s->st;
        if (s->f1304 == 0) InfoMatrix_PlayPanelMotion(s, 6);
        else if (s->f1304 == 1 || s->f1304 == 2) InfoMatrix_PlayPanelMotion(s, 8);
        else if (s->f1304 == 3) InfoMatrix_PlayPanelMotion(s, 7);
        InfoMatrixGroups_MarkSeen(s->f192C);
        InfoMatrix_SetPhase(t, 4);
        break;
    }
    case 4:
        if (s->f1304 == 0) { if (InfoMatrixEx_IsMotionStop(s, 6)) { s->f1300 = 1; s->f1304 = 0; InfoMatrix_SetPhase(&s->st, 2); } }
        else if (s->f1304 == 1 || s->f1304 == 2) { if (InfoMatrixEx_IsMotionStop(s, 8)) { s->f1300 = 1; s->f1304 = 0; InfoMatrix_SetPhase(&s->st, 2); } }
        else if (s->f1304 == 3) { if (InfoMatrixEx_IsMotionStop(s, 7)) { s->f1300 = 1; s->f1304 = 0; InfoMatrix_SetPhase(&s->st, 2); } }
        break;
    case 5: {
        Sel h = s->st.sel;
        State *t = &s->st;
        h.b = 0;
        InfoMatrix_SetParam(t, &h);
        Layout *l = &s->l170;
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 0, 1, 0);
        int id = 0x13D0005;
        if (h.c == 1) id = 0x13D0006;
        else if (h.c == 2) id = 0x13D0007;
        Layout_SetPartNamed(l, s_mtx_b01, id);
        InfoMatrix_SetPhase(t, 6);
        break;
    }
    case 6:
        if (Layout_IsMotionStop(&s->l170)) InfoMatrix_SetPhase(&s->st, 7);
        break;
    case 7:
        if (MenuInput_IsCrossPressed(1)) {
            InfoMatrix_SetPhase(&s->st, 8);
        } else {
            int m = TextField_CalcHeight(InfoMatrix_GetCurrentText(s), 28) - 7;
            if (m < 0) m = 0;
            Sel h = s->st.sel;
            int r = MenuInput_SelectUpDown(&h.b, m, 0, false);
            if (r) {
                InfoMatrix_SetParam(&s->st, &h);
                if (r == 1) ScrollBar_ScrollUp(&s->f61C0, 1);
                else if (r == 2) ScrollBar_ScrollDown(&s->f61C0, 1);
            }
        }
        break;
    case 8:
        Layout_PlayMotion(&s->l170, 1, 1, 0);
        InfoMatrix_SetPhase(&s->st, 9);
        break;
    case 9: {
        if (Layout_IsMotionStop(&s->l170)) {
            Layout_SetFlags(&s->l170, g_LayoutHidden);
            s->f1308 = 0;
            InfoMatrix_SetPhase(&s->st, 2);
        }
        break;
    }
    }
}
