#include "game/layout.h"
#include "game/panel_surface.h"
#include "game/vec_copy.h"
#include "game/text_field_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/info_matrix_groups_funcs.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/se_funcs.h"
#include "game/surface_funcs.h"
#include "game/selection_parts.h"
#include "game/layout_globals.h"
#include "game/text_globals.h"
#include "game/se_ids.h"

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;

    Color() {}

    Color(int c) { v = c; }
};

struct Bar {
    char p[0x98];
};

struct Sel {
    int a, b, c;
    bool d, e;

    Sel(const Sel &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {}
};

struct State {
    char p[0x10];
    int st;
    Sel sel;
    char q[0xC];
};

extern "C" {
extern int D_08A2D920, D_08A2D940;
extern Pos2 D_08A2D930, D_08A2D950;
extern const char *g_InfoMatrixDetailSharCsr01Part, *g_InfoMatrixDetailSharCsr02Part;
extern const char s_mtx_b01[1];
void InfoMatrix_SetPhase(State *, int);
void InfoMatrix_SetParam(State *, const Sel *);
void Layout_ClearFlags(Layout *, int);
void Layout_SetFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, bool, int);
int Layout_IsMotionStop(Layout *);
int Layout_SetPartNamed(Layout *, const char *, int);
void Layout_OverridePartColor(Layout *, int, Color);
void Layout_SetAllPartOffsets(Layout *, const Pos2 *);
void Layout_GetPartPos(Layout *, int, Pos2 *);
Color Layout_GetPartColorNamed(Layout *, const char *);
int MenuInput_IsCirclePressed(int);
int MenuInput_IsCrossPressed(bool);
int InfoMatrix_CheckRule(void *, int, int);
int MenuInput_SelectLeftRightShoulder(int *, int, int, int, int);
int MenuInput_SelectUpDown(int *, int, int, bool);
}

struct Ind : Layout {
    void SetC(Color c)
    {
        for (int i = 0; i < partCount; i++)
            Layout_OverridePartColor(this, i, c);
    }

    void Fill(Color c) { SetC(c); }
};

struct InfoMatrixView {
    char p[0x50];
    Layout l50, lB0, l110, l170;
    char p1D0[0x500];
    Surface s6D0[5];
    char p860[0x9B0];
    State st;
    Ind i1240, i12A0;
    int openStep, tab, viewMode, charaPanelState, openedFromGame;
    char p1314[0xC];
    char rules[0x5EC];
    char texts[0x20];
    char current[0x4894];
    Bar scrollBar;
    bool tabMoving;
    int Txt(int k, const Sel *t);
};

extern "C" {
void InfoMatrix_PlayPanelMotion(InfoMatrixView *, int);
int InfoMatrix_GetText(InfoMatrixView *, int, int, int);
void InfoMatrix_UpdateCharaPanel(InfoMatrixView *);
void InfoMatrix_SetTabImages(InfoMatrixView *);
int InfoMatrix_GetCurrentText(InfoMatrixView *);
}

inline int Txt(InfoMatrixView *s, int k, const Sel *t)
{
    return InfoMatrix_GetText(s, k, s->tab, t->c);
}

inline int InfoMatrixView::Txt(int k, const Sel *t)
{
    return InfoMatrix_GetText(this, k, tab, t->c);
}

extern "C" void InfoMatrix_UpdateDetail(InfoMatrixView *matrix)
{
    switch (matrix->st.st) {
    case 0: {
        Sel h = matrix->st.sel;
        State *t = &matrix->st;
        if (!h.e) {
            InfoMatrix_SetPhase(t, 2);
        } else {
            Layout_ClearFlags(&matrix->lB0, g_LayoutHidden);
            Layout_ClearFlags(&matrix->l110, g_LayoutHidden);
            h.e = false;
            InfoMatrix_SetParam(t, &h);
            InfoMatrix_PlayPanelMotion(matrix, 0);
            InfoMatrix_SetPhase(t, 1);
        }
        break;
    }
    case 1:
        if (InfoMatrixEx_IsMotionStop((InfoMatrix *)matrix, 0)) {
            matrix->charaPanelState = 4;
            InfoMatrix_SetPhase(&matrix->st, 2);
        }
        break;
    case 2: {
        if (matrix->tabMoving == true) {
            if (matrix->tab == 0) {
                if (InfoMatrixEx_IsMotionStop((InfoMatrix *)matrix, 5))
                    matrix->tabMoving = false;
            } else if (matrix->tab == 1) {
                if (InfoMatrixEx_IsMotionStop((InfoMatrix *)matrix, 10))
                    matrix->tabMoving = false;
            } else if (matrix->tab == 2) {
                if (InfoMatrixEx_IsMotionStop((InfoMatrix *)matrix, 10))
                    matrix->tabMoving = false;
            } else if (matrix->tab == 3) {
                if (InfoMatrixEx_IsMotionStop((InfoMatrix *)matrix, 11))
                    matrix->tabMoving = false;
            }
        } else if (MenuInput_IsCirclePressed(-1)) {
            int se = 7;
            void *obj = matrix->texts;
            if (obj) {
                if (matrix->viewMode == 0) {
                    if (matrix->tab != 0) {
                        bool ok = false;
                        Sel *g = &matrix->st.sel;
                        int k = g->a;
                        switch (matrix->tab) {
                        case 1:
                            switch (g->c) {
                            case 0:
                                if (InfoMatrix_CheckRule(matrix->rules, 6, k) ||
                                    InfoMatrix_CheckRule(matrix->rules, 7, k))
                                    ok = true;
                                break;
                            case 1:
                                if (InfoMatrix_CheckRule(matrix->rules, 8, k) ||
                                    InfoMatrix_CheckRule(matrix->rules, 9, k))
                                    ok = true;
                                break;
                            case 2:
                                if (InfoMatrix_CheckRule(matrix->rules, 10, k) ||
                                    InfoMatrix_CheckRule(matrix->rules, 11, k))
                                    ok = true;
                                break;
                            }
                            break;
                        case 2:
                            switch (g->c) {
                            case 0:
                                if (InfoMatrix_CheckRule(matrix->rules, 0x15, k))
                                    ok = true;
                                if (InfoMatrix_CheckRule(matrix->rules, 0x16, k))
                                    ok = true;
                                break;
                            case 1:
                                if (InfoMatrix_CheckRule(matrix->rules, 0x17, k))
                                    ok = true;
                                if (InfoMatrix_CheckRule(matrix->rules, 0x18, k))
                                    ok = true;
                                break;
                            case 2:
                                if (InfoMatrix_CheckRule(matrix->rules, 0x19, k))
                                    ok = true;
                                if (InfoMatrix_CheckRule(matrix->rules, 0x1A, k))
                                    ok = true;
                                break;
                            }
                            break;
                        case 3:
                            switch (g->c) {
                            case 0:
                                if (InfoMatrix_CheckRule(matrix->rules, 12, k) ||
                                    InfoMatrix_CheckRule(matrix->rules, 13, k))
                                    ok = true;
                                break;
                            case 1:
                                if (InfoMatrix_CheckRule(matrix->rules, 14, k) ||
                                    InfoMatrix_CheckRule(matrix->rules, 15, k))
                                    ok = true;
                                break;
                            }
                            break;
                        }
                        if (ok) {
                            matrix->viewMode = 1;
                            InfoMatrix_SetPhase(&matrix->st, 5);
                            se = 0x2C;
                            const Sel *t = g;
                            if (!D_08A2D920) {
                                D_08A2D920 = 1;
                                D_08A2D930.x = g_DefaultTextSize;
                                D_08A2D930.y = g_DefaultTextSize + 12.0f;
                            }
                            int h1 = TextField_CalcHeight(InfoMatrix_GetText(matrix, k, matrix->tab, t->c), 28);
                            ScrollBar_SetupEx(
                                (ScrollBar *)&matrix->scrollBar, 177.0f, h1 * D_08A2D930.y, 0xFFBEB450, 0xFF323232, h1 - 7, 1, 8);
                            Pos2 pos(452.0f, 58.0f);
                            ScrollBar_SetPos(&matrix->scrollBar, &pos);
                            ScrollBar_SetAdditive((ScrollBar *)&matrix->scrollBar);
                        }
                        Se_Play(se);
                    }
                }
            }
        } else {
            if (MenuInput_IsCrossPressed(1)) {
                InfoMatrix_SetPhase(&matrix->st, 3);
            } else {
                InfoMatrix_UpdateCharaPanel(matrix);
                if (matrix->viewMode == 0) {
                    int mv = 0;
                    if (!matrix->tabMoving)
                        mv = MenuInput_SelectLeftRightShoulder(&matrix->tab, 3, 0, 1, 0);
                    if (mv) {
                        Se_Play(SE_SWITCH_TAB);
                        Sel h = matrix->st.sel;
                        h.b = 0;
                        h.c = 0;
                        InfoMatrix_SetTabImages(matrix);
                        if (matrix->tab == 0) {
                            InfoMatrix_PlayPanelMotion(matrix, 5);
                            matrix->tabMoving = true;
                        } else if (matrix->tab == 1) {
                            InfoMatrix_PlayPanelMotion(matrix, 10);
                            matrix->tabMoving = true;
                        } else if (matrix->tab == 2) {
                            InfoMatrix_PlayPanelMotion(matrix, 10);
                            matrix->tabMoving = true;
                        } else if (matrix->tab == 3) {
                            InfoMatrix_PlayPanelMotion(matrix, 11);
                            matrix->tabMoving = true;
                        }
                        InfoMatrix_SetParam(&matrix->st, &h);
                    }
                    if (matrix->tab != 0) {
                        const char *nm = g_InfoMatrixDetailSharCsr02Part;
                        int cnt = 2;
                        if (matrix->tab == 3) {
                            nm = g_InfoMatrixDetailSharCsr01Part;
                            cnt = 1;
                        }
                        Sel h = matrix->st.sel;
                        if (MenuInput_SelectUpDown(&h.c, cnt, 0, true)) {
                            if (!D_08A2D940) {
                                D_08A2D940 = 1;
                                D_08A2D950.x = g_DefaultTextSize;
                                D_08A2D950.y = g_DefaultTextSize + 12.0f;
                            }
                            int h1 = TextField_CalcHeight(InfoMatrix_GetText(matrix, h.a, matrix->tab, h.c), 28);
                            ScrollBar_SetupEx(
                                (ScrollBar *)&matrix->scrollBar, 177.0f, h1 * D_08A2D950.y, 0xFFBEB450, 0xFF323232, h1 - 7, 1, 8);
                            Pos2 pos(452.0f, 58.0f);
                            ScrollBar_SetPos(&matrix->scrollBar, &pos);
                            ScrollBar_SetAdditive((ScrollBar *)&matrix->scrollBar);
                        }
                        Color c = Layout_GetPartColorNamed(&matrix->lB0, nm);
                        matrix->i12A0.SetC(c);
                        Pos2 p(0.0f, 0.0f);
                        Layout_GetPartPos(&matrix->lB0, Layout_FindPart(&matrix->lB0, (int)nm), &p);
                        Layout_SetAllPartOffsets(&matrix->i12A0, &p);
                        InfoMatrix_SetParam(&matrix->st, &h);
                    }
                }
            }
        }
        for (int i = 0; i < 5; i++)
            Surface_SetResource(&matrix->s6D0[i], -1);
        if (matrix->tab == 0)
            InfoMatrixEx_UpdateIcons((InfoMatrix *)matrix);
        break;
    }
    case 3: {
        State *t = &matrix->st;
        if (matrix->tab == 0)
            InfoMatrix_PlayPanelMotion(matrix, 6);
        else if (matrix->tab == 1 || matrix->tab == 2)
            InfoMatrix_PlayPanelMotion(matrix, 8);
        else if (matrix->tab == 3)
            InfoMatrix_PlayPanelMotion(matrix, 7);
        InfoMatrixGroups_MarkSeen((MenuGroups *)matrix->current);
        InfoMatrix_SetPhase(t, 4);
        break;
    }
    case 4:
        if (matrix->tab == 0) {
            if (InfoMatrixEx_IsMotionStop((InfoMatrix *)matrix, 6)) {
                matrix->openStep = 1;
                matrix->tab = 0;
                InfoMatrix_SetPhase(&matrix->st, 2);
            }
        } else if (matrix->tab == 1 || matrix->tab == 2) {
            if (InfoMatrixEx_IsMotionStop((InfoMatrix *)matrix, 8)) {
                matrix->openStep = 1;
                matrix->tab = 0;
                InfoMatrix_SetPhase(&matrix->st, 2);
            }
        } else if (matrix->tab == 3) {
            if (InfoMatrixEx_IsMotionStop((InfoMatrix *)matrix, 7)) {
                matrix->openStep = 1;
                matrix->tab = 0;
                InfoMatrix_SetPhase(&matrix->st, 2);
            }
        }
        break;
    case 5: {
        Sel h = matrix->st.sel;
        State *t = &matrix->st;
        h.b = 0;
        InfoMatrix_SetParam(t, &h);
        Layout *l = &matrix->l170;
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 0, 1, 0);
        int id = 0x13D0005;
        if (h.c == 1)
            id = 0x13D0006;
        else if (h.c == 2)
            id = 0x13D0007;
        Layout_SetPartNamed(l, s_mtx_b01, id);
        InfoMatrix_SetPhase(t, 6);
        break;
    }
    case 6:
        if (Layout_IsMotionStop(&matrix->l170))
            InfoMatrix_SetPhase(&matrix->st, 7);
        break;
    case 7:
        if (MenuInput_IsCrossPressed(1)) {
            InfoMatrix_SetPhase(&matrix->st, 8);
        } else {
            int m = TextField_CalcHeight(InfoMatrix_GetCurrentText(matrix), 28) - 7;
            if (m < 0)
                m = 0;
            Sel h = matrix->st.sel;
            int r = MenuInput_SelectUpDown(&h.b, m, 0, false);
            if (r) {
                InfoMatrix_SetParam(&matrix->st, &h);
                if (r == 1)
                    ScrollBar_ScrollUp((ScrollBar *)&matrix->scrollBar, 1);
                else if (r == 2)
                    ScrollBar_ScrollDown((ScrollBar *)&matrix->scrollBar, 1);
            }
        }
        break;
    case 8:
        Layout_PlayMotion(&matrix->l170, 1, 1, 0);
        InfoMatrix_SetPhase(&matrix->st, 9);
        break;
    case 9: {
        if (Layout_IsMotionStop(&matrix->l170)) {
            Layout_SetFlags(&matrix->l170, g_LayoutHidden);
            matrix->viewMode = 0;
            InfoMatrix_SetPhase(&matrix->st, 2);
        }
        break;
    }
    }
}
