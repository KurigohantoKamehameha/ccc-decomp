#include "game/panel_surface.h"
#include "game/text_funcs.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/state_prop.h"
#include "game/chunk_funcs.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/surface_funcs.h"
#include "game/selection_parts.h"
#include "game/info_matrix_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/info_matrix_globals.h"
#include "game/surface_globals.h"

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

extern "C" {
void Layout_OverridePartColor(Layout *, int, int);
}

inline void Show(Surface *surface)
{
    surface->flags &= ~g_SurfaceHidden;
}

inline void Hide(Surface *surface)
{
    surface->flags |= g_SurfaceHidden;
}

inline void SetCol(Surface *surface, int c)
{
    surface->color = c;
}

inline void SetAlpha(Surface *surface, const Color &c)
{
    surface->color = (((c.v >> 24) & 0xFF) << 24) | (((surface->color >> 16) & 0xFF) << 16) |
                     (((surface->color >> 8) & 0xFF) << 8) | (surface->color & 0xFF);
}

struct Sel {
    int id, f4, slot;
    bool finished, fD;

    Sel(const Sel &o) : id(o.id), f4(o.f4), slot(o.slot), finished(o.finished), fD(o.fD) {}
};

struct Ind : Layout {
    void Fill(Color c)
    {
        for (int i = 0; i < partCount; i++)
            Layout_OverridePartColor(this, i, c.v);
    }
};

struct Matrix {
    char p[0x214];
    float pulse;
    char q[0x5F8];
};

struct InfoMatrixView {
    char p[0x50];
    Layout l50, lB0, l110, l170;
    Surface s1D0[8], s450[8], s6D0[5], s860[8], sAE0[13], sEF0[3], sFE0[3], s10D0, s1120[3];
    char seq[0x14];
    Sel sel;
    char p1234[0xC];
    Ind i1240, i12A0;
    int f1300, tab, f1308, f130C, f1310;
    char textRef[0xC];
    char rules[0x64];
    char head[4][0x20];
    char text[10][0x80];
    char p1904[0x28];
    Matrix current;
    Matrix f213C[8];
};

extern "C" {
extern const ScreenStateFunc InfoMatrix_UpdateOpen_method;
extern const ScreenStateFunc InfoMatrix_UpdateMain_method;
extern const ScreenStateFunc InfoMatrix_UpdateClose_method;
extern const char s_shar_32x32_00_3[1], s_shar_csr_00_2[1], s_font_00[1], s_mtx_slt_02[1], s_mtx_no_01[1];
extern const int g_InfoMatrixCharaImages[8];
extern const char *g_InfoMatrixSharCsr01Part, *g_InfoMatrixShar32x3201Part, *g_InfoMatrixSharCsr02Part,
    *g_InfoMatrixShar32x3202Part, *g_InfoMatrixMtxWiseup00Part, *g_InfoMatrixFont01Part2, *g_InfoMatrixFont02Part,
    *g_InfoMatrixFont06Part, *g_InfoMatrixFont03Part, *g_InfoMatrixFont04Part, *g_InfoMatrixFont05Part,
    *g_InfoMatrixMtxRank00Part, *g_InfoMatrixMtxCls00Part, *g_InfoMatrixMtxWiseup01Part, *g_InfoMatrixMtxSkill00Part;
int Layout_SetPartOffsetNamed(Layout *, const char *, const Pos2 *);
void Layout_Update(Layout *);
void Layout_GetPartPos(Layout *, int, Pos2 *);
Color Layout_GetPartColor(Layout *, int);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Layout_SetAllPartOffsets(Layout *, const Pos2 *);
void Layout_DrawText(Layout *, const Pos2 *, const Pos2 *, const char *, int, int, int);
void Layout_DrawTextNamed(Layout *, const char *, const Pos2 *, const char *, const Pos2 *, int, int, int, bool);
void Layout_DrawFormattedText(Layout *, const Pos2 *, const Pos2 *, const char *, int, int, int, int);
Pos2 Vfpu_Vec2Add(const Pos2 &, const Pos2 &);
}

inline Pos2 operator+(const Pos2 &a, const Pos2 &b)
{
    return Vfpu_Vec2Add(a, b);
}

inline Pos2 &operator+=(Pos2 &a, const Pos2 &b)
{
    a = a + b;
    return a;
}

inline int Rgba(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

inline int CurId(InfoMatrixView *infoMatrix)
{
    const Sel &r = infoMatrix->sel;
    return r.id;
}

void InfoMatrix_Update(InfoMatrixView *infoMatrix)
{
    InfoMatrix_CallState(infoMatrix->seq, infoMatrix);
    {
        Pos2 p(0.0f, CurId(infoMatrix) * 21.0f);
        Layout_SetPartOffsetNamed(&infoMatrix->lB0, s_shar_32x32_00_3, &p);
    }
    if (infoMatrix->f1300 == 2 && infoMatrix->tab != 0) {
        Sel t = infoMatrix->sel;
        float h = 55.0f;
        if (infoMatrix->tab == 3)
            h = 71.0f;
        Pos2 p(0.0f, h * t.slot);
        Layout_SetPartOffsetNamed(&infoMatrix->lB0, g_InfoMatrixSharCsr01Part, &p);
        Layout_SetPartOffsetNamed(&infoMatrix->lB0, g_InfoMatrixShar32x3201Part, &p);
        Layout_SetPartOffsetNamed(&infoMatrix->lB0, g_InfoMatrixSharCsr02Part, &p);
        Layout_SetPartOffsetNamed(&infoMatrix->lB0, g_InfoMatrixShar32x3202Part, &p);
    }
    Layout_Update(&infoMatrix->l110);
    Layout_Update(&infoMatrix->l50);
    Layout_Update(&infoMatrix->lB0);
    Layout_Update(&infoMatrix->l170);
    InfoMatrix_UpdatePulse(&infoMatrix->current);
    {
        Color c;
        c.v = 0;
        infoMatrix->i1240.Fill(c);
        infoMatrix->i12A0.Fill(c);
    }
    if (infoMatrix->f1300 == 1) {
        float y = CurId(infoMatrix) * 21.0f;
        int part = Layout_FindPart(&infoMatrix->lB0, (int)s_shar_csr_00_2);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->lB0, part, &p);
        p.y += y;
        Layout_SetAllPartOffsets(&infoMatrix->i1240, &p);
        Color c = Layout_GetPartColor(&infoMatrix->lB0, part);
        infoMatrix->i1240.Fill(c);
    }
    Sel *sb = &infoMatrix->sel;
    if (InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateClose_method)) {
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->s860[i]);
        if (infoMatrix->f1300 == 1) {
            int part = Layout_FindPart(&infoMatrix->lB0, (int)s_font_00);
            Color c = Layout_GetPartColor(&infoMatrix->lB0, part);
            c.v = c.a << 24 | 0xF0F0F0;
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->lB0, part, &p);
            p.x -= 8.0f;
            Pos2 q(0.0f, 0.0f);
            Layout_GetPartPos(
                &infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxWiseup00Part), &q);
            Color e = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixMtxWiseup00Part);
            for (int i = 0; i < 8; i++) {
                int k = i;
                if (InfoMatrix_HasAnyGroup((unsigned int)&infoMatrix->f213C[i], k)) {
                    Color d = e;
                    if (d.a >= 0xFF)
                        d.a = (int)infoMatrix->current.pulse;
                    Show(&infoMatrix->s860[i]);
                    (*(Pos2 *)&infoMatrix->s860[i].pos) = q;
                    SetAlpha(&infoMatrix->s860[i], d);
                }
                int col = c.v;
                if (i == sb->id)
                    col = Rgba(0x0D, 0x30, 0x48, c.a);
                const char *t = (const char *)InfoMatrix_GetCharaName((InfoMatrix *)infoMatrix, k);
                if (!t)
                    t = (const char *)Chunk_Find(infoMatrix->textRef, 0);
                Layout_DrawText(&infoMatrix->lB0, &p, &g_InfoMatrixTextSize, t, col, 0, 3);
                p.y += 21.0f;
                q.y += 21.0f;
            }
        }
        if (infoMatrix->tab == 0) {
            Sel t = infoMatrix->sel;
            int id = t.id;
            Pos2 v(-8.0f, 0.0f);
            Color c1 = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixFont01Part2);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0, id))
                Layout_DrawTextNamed(&infoMatrix->lB0, g_InfoMatrixFont01Part2, &g_InfoMatrixTextSize,
                    infoMatrix->head[0], &v, 0, 3, c1.a << 24 | 0xF0F0F0, true);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 1, id))
                Layout_DrawTextNamed(&infoMatrix->lB0, g_InfoMatrixFont01Part2, &g_InfoMatrixTextSize,
                    infoMatrix->head[1], &v, 0, 3, c1.a << 24 | 0xF0F0F0, true);
            Color c2 = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixFont02Part);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 2, id))
                Layout_DrawTextNamed(&infoMatrix->lB0, g_InfoMatrixFont02Part, &g_InfoMatrixTextSize,
                    infoMatrix->head[2], &v, 0, 3, c2.a << 24 | 0xF0F0F0, true);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 3, id))
                Layout_DrawTextNamed(&infoMatrix->lB0, g_InfoMatrixFont02Part, &g_InfoMatrixTextSize,
                    infoMatrix->head[3], &v, 0, 3, c2.a << 24 | 0xF0F0F0, true);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 6, id)) {
                const char *t = infoMatrix->text[0];
                bool ruby = Text_HasRuby((char *)t);
                const char *nm = ruby ? g_InfoMatrixFont06Part : g_InfoMatrixFont03Part;
                Pos2 p(0.0f, 0.0f);
                Layout_GetPartPos(&infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)nm), &p);
                p.x += -8.0f;
                if (ruby)
                    p.y += -2.0f;
                Color c = Layout_GetPartColorNamed(&infoMatrix->lB0, nm);
                c.r = c.g = c.b = 0xF0;
                Layout_DrawFormattedText(&infoMatrix->lB0, &p, &g_InfoMatrixTextSize, t, 0x100, c.v, 0, 3);
            } else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 7, id)) {
                const char *t = infoMatrix->text[1];
                bool ruby = Text_HasRuby((char *)t);
                const char *nm = ruby ? g_InfoMatrixFont06Part : g_InfoMatrixFont03Part;
                Pos2 p(0.0f, 0.0f);
                Layout_GetPartPos(&infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)nm), &p);
                p.x += -8.0f;
                if (ruby)
                    p.y += -2.0f;
                Color c = Layout_GetPartColorNamed(&infoMatrix->lB0, nm);
                c.r = c.g = c.b = 0xF0;
                Layout_DrawFormattedText(&infoMatrix->lB0, &p, &g_InfoMatrixTextSize, t, 0x100, c.v, 0, 3);
            }
            {
                Color c3 = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixFont04Part);
                c3.r = c3.g = c3.b = 0xF0;
                if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 8, id))
                    Layout_DrawTextNamed(&infoMatrix->lB0, g_InfoMatrixFont04Part, &g_InfoMatrixTextSize,
                        infoMatrix->text[2], &v, 0x40, 3, c3.v, true);
                else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 9, id))
                    Layout_DrawTextNamed(&infoMatrix->lB0, g_InfoMatrixFont04Part, &g_InfoMatrixTextSize,
                        infoMatrix->text[3], &v, 0x40, 3, c3.v, true);
            }
            {
                Color c4 = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixFont05Part);
                c4.r = c4.g = c4.b = 0xF0;
                if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 10, id))
                    Layout_DrawTextNamed(&infoMatrix->lB0, g_InfoMatrixFont05Part, &g_InfoMatrixTextSize,
                        infoMatrix->text[4], &v, 0x40, 3, c4.v, true);
                else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 11, id))
                    Layout_DrawTextNamed(&infoMatrix->lB0, g_InfoMatrixFont05Part, &g_InfoMatrixTextSize,
                        infoMatrix->text[5], &v, 0x40, 3, c4.v, true);
            }
        }
    }
    {
        int part = Layout_FindPart(&infoMatrix->lB0, (int)s_mtx_slt_02);
        Color c = Layout_GetPartColor(&infoMatrix->lB0, part);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->lB0, part, &p);
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->s1D0[i]);
        for (int i = 0; i < 8; i++) {
            if (InfoMatrix_IsCharaKnown((InfoMatrix *)infoMatrix, i) == 1)
                Surface_SetResource(&infoMatrix->s1D0[i], g_InfoMatrixCharaImages[i]);
            else
                Surface_SetResource(&infoMatrix->s1D0[i], 0x13D0071);
            Show(&infoMatrix->s1D0[i]);
            int col = c.v;
            if (i == sb->id)
                col = Rgba(0x0D, 0x30, 0x48, c.a);
            SetCol(&infoMatrix->s1D0[i], col);
            (*(Pos2 *)&infoMatrix->s1D0[i].pos) = p;
            p.y += 21.0f;
        }
    }
    {
        int part = Layout_FindPart(&infoMatrix->lB0, (int)s_mtx_no_01);
        Color c = Layout_GetPartColor(&infoMatrix->lB0, part);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->lB0, part, &p);
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->s450[i]);
        for (int i = 0; i < 8; i++) {
            Show(&infoMatrix->s450[i]);
            int col = c.v;
            if (i == sb->id)
                col = Rgba(0x0D, 0x30, 0x48, c.a);
            SetCol(&infoMatrix->s450[i], col);
            (*(Pos2 *)&infoMatrix->s450[i].pos) = p;
            p.y += 21.0f;
        }
    }
    {
        Color c = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixMtxRank00Part);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxRank00Part), &p);
        for (int i = 0; i < 5; i++) {
            (*(Pos2 *)&infoMatrix->s6D0[i].pos) = p;
            SetAlpha(&infoMatrix->s6D0[i], c);
            p.x += 59.0f;
        }
    }
    {
        Color c = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixMtxCls00Part);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxCls00Part), &p);
        (*(Pos2 *)&infoMatrix->s10D0.pos) = p;
        SetAlpha(&infoMatrix->s10D0, c);
    }
    for (int i = 0; i < 13; i++)
        Hide(&infoMatrix->sAE0[i]);
    if (infoMatrix->f1300 == 2 && infoMatrix->tab == 0) {
        Color c;
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 4, sb->id) ||
            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 5, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->lB0, 0x15, &p);
            p.x -= 2.0f;
            Color d = Layout_GetPartColor(&infoMatrix->lB0, 0x15);
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            Show(&infoMatrix->sAE0[0]);
            (*(Pos2 *)&infoMatrix->sAE0[0].pos) = p;
            SetAlpha(&infoMatrix->sAE0[0], d);
        }
        c = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixMtxWiseup01Part);
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 0, sb->id) ||
            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 1, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(
                &infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxWiseup01Part), &p);
            p.y += 22.0f;
            Show(&infoMatrix->sAE0[1]);
            (*(Pos2 *)&infoMatrix->sAE0[1].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[1], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 2, sb->id) ||
            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 3, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(
                &infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxWiseup01Part), &p);
            Show(&infoMatrix->sAE0[2]);
            (*(Pos2 *)&infoMatrix->sAE0[2].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[2], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 6, sb->id) ||
            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 7, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(
                &infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxWiseup01Part), &p);
            p.y += 49.0f;
            Show(&infoMatrix->sAE0[3]);
            (*(Pos2 *)&infoMatrix->sAE0[3].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[3], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 8, sb->id) ||
            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 9, sb->id) ||
            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 10, sb->id) ||
            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 11, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(
                &infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxWiseup01Part), &p);
            p.y += 80.0f;
            Show(&infoMatrix->sAE0[4]);
            (*(Pos2 *)&infoMatrix->sAE0[4].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[4], d);
        }
        Pos2 off(-2.0f, 1.0f);
        Pos2 arr[3];
        c = Layout_GetPartColor(&infoMatrix->lB0, 0x1A);
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 16, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->lB0, 0x1A, &p);
            p += off;
            Show(&infoMatrix->sAE0[5]);
            (*(Pos2 *)&infoMatrix->sAE0[5].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[5], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 17, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->lB0, 0x1A, &p);
            p.x += 57.0f;
            p += off;
            Show(&infoMatrix->sAE0[6]);
            (*(Pos2 *)&infoMatrix->sAE0[6].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[6], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 18, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->lB0, 0x1A, &p);
            p.x += 114.0f;
            p += off;
            Show(&infoMatrix->sAE0[7]);
            (*(Pos2 *)&infoMatrix->sAE0[7].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[7], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 19, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->lB0, 0x1A, &p);
            p.x += 171.0f;
            p += off;
            Show(&infoMatrix->sAE0[8]);
            (*(Pos2 *)&infoMatrix->sAE0[8].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[8], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 20, sb->id)) {
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->lB0, 0x1A, &p);
            p.x += 228.0f;
            p += off;
            Show(&infoMatrix->sAE0[9]);
            (*(Pos2 *)&infoMatrix->sAE0[9].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[9], d);
        }
        for (int i = 0; i < 3; i++) {
            arr[i].x = arr[i].y = 0.0f;
            int n = 0x30;
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x15 + i * 2, sb->id) == 1)
                n = InfoMatrix_GetEntryState((signed char *)infoMatrix, i);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x16 + i * 2, sb->id) == 1)
                n = InfoMatrix_GetEntryState((signed char *)infoMatrix, i);
            int a = -1;
            int b = 0;
            if (InfoMatrix_GetNameImage((int)infoMatrix, n, &a, &b))
                arr[i].x = (float)b;
        }
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxSkill00Part), &pos);
        c = Layout_GetPartColorNamed(&infoMatrix->lB0, g_InfoMatrixMtxSkill00Part);
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 21, sb->id)) {
            Pos2 p(pos);
            Show(&infoMatrix->sAE0[10]);
            (*(Pos2 *)&infoMatrix->sAE0[10].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[10], d);
        } else if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 22, sb->id)) {
            Pos2 p(pos);
            Show(&infoMatrix->sAE0[10]);
            (*(Pos2 *)&infoMatrix->sAE0[10].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[10], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 23, sb->id)) {
            Pos2 p(pos);
            p += arr[0];
            Show(&infoMatrix->sAE0[11]);
            (*(Pos2 *)&infoMatrix->sAE0[11].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[11], d);
        } else if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 24, sb->id)) {
            Pos2 p(pos);
            p += arr[0];
            Show(&infoMatrix->sAE0[11]);
            (*(Pos2 *)&infoMatrix->sAE0[11].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[11], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 25, sb->id)) {
            Pos2 p(pos);
            p += arr[0];
            p += arr[1];
            Show(&infoMatrix->sAE0[12]);
            (*(Pos2 *)&infoMatrix->sAE0[12].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[12], d);
        } else if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)&infoMatrix->current, 26, sb->id)) {
            Pos2 p(pos);
            p += arr[0];
            p += arr[1];
            Show(&infoMatrix->sAE0[12]);
            (*(Pos2 *)&infoMatrix->sAE0[12].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sAE0[12], d);
        }
    }
    if (InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateClose_method)) {
        Sel *sd = &infoMatrix->sel;
        const char *n1 = 0;
        bool b1 = false;
        const char *n2 = 0;
        bool b2 = false;
        const char *n3 = 0;
        bool b3 = false;
        InfoMatrix_GetTabNames(
            &infoMatrix->current, sd->id, infoMatrix->tab, (char **)&n1, &b1, (char **)&n2, &b2, (char **)&n3, &b3);
        Pos2 p(0.0f, 0.0f);
        Color c;
        if (b1) {
            Layout_GetPartPos(&infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)n1), &p);
            c = Layout_GetPartColorNamed(&infoMatrix->lB0, n1);
            Show(&infoMatrix->sFE0[0]);
            (*(Pos2 *)&infoMatrix->sFE0[0].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sFE0[0], d);
        } else
            Hide(&infoMatrix->sFE0[0]);
        if (b2) {
            Layout_GetPartPos(&infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)n2), &p);
            c = Layout_GetPartColorNamed(&infoMatrix->lB0, n2);
            Show(&infoMatrix->sFE0[1]);
            (*(Pos2 *)&infoMatrix->sFE0[1].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sFE0[1], d);
        } else
            Hide(&infoMatrix->sFE0[1]);
        if (b3) {
            Layout_GetPartPos(&infoMatrix->lB0, Layout_FindPart(&infoMatrix->lB0, (int)n3), &p);
            c = Layout_GetPartColorNamed(&infoMatrix->lB0, n3);
            Show(&infoMatrix->sFE0[2]);
            (*(Pos2 *)&infoMatrix->sFE0[2].pos) = p;
            Color d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->sFE0[2], d);
        } else
            Hide(&infoMatrix->sFE0[2]);
    }
    if (InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)infoMatrix->seq, InfoMatrix_UpdateClose_method)) {
        Sel *sc = &infoMatrix->sel;
        int part = Layout_FindPart(&infoMatrix->lB0, (int)g_InfoMatrixMtxSkill00Part);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->lB0, part, &p);
        Color c = Layout_GetPartColor(&infoMatrix->lB0, part);
        for (int i = 0; i < 3; i++) {
            int n = 0x30;
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x15 + i * 2, sc->id) == 1)
                n = InfoMatrix_GetEntryState((signed char *)infoMatrix, i);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x16 + i * 2, sc->id) == 1)
                n = InfoMatrix_GetEntryState((signed char *)infoMatrix, i);
            int a = -1;
            int b = 0;
            if (InfoMatrix_GetNameImage((int)infoMatrix, n, &a, &b)) {
                (*(Pos2 *)&infoMatrix->s1120[i].pos) = p;
                Surface_SetResource(&infoMatrix->s1120[i], a);
                SetAlpha(&infoMatrix->s1120[i], c);
                Show(&infoMatrix->s1120[i]);
                p.x += (float)b;
            } else
                Hide(&infoMatrix->s1120[i]);
        }
    }
    MenuIndicator_Update(&infoMatrix->i1240);
    MenuIndicator_Update(&infoMatrix->i12A0);
    if (sb->finished == 1)
        InfoMatrix_Close();
}
