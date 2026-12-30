#include "game/info_matrix.h"
#include "game/vfpu_funcs.h"
#include "game/layout_funcs.h"
#include "game/menu_groups.h"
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

inline void SetAlpha(Surface *surface, const LayoutColor &c)
{
    surface->color = ((((int)c.word >> 24) & 0xFF) << 24) | (((surface->color >> 16) & 0xFF) << 16) |
                     (((surface->color >> 8) & 0xFF) << 8) | (surface->color & 0xFF);
}

inline void SetPartColors(Layout *layout, LayoutColor c)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_OverridePartColor(layout, i, c);
}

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
}

inline Pos2W operator+(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

inline Pos2W &operator+=(Pos2W &a, const Pos2W &b)
{
    a = a + b;
    return a;
}

inline int Rgba(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

inline int CurId(InfoMatrix *infoMatrix)
{
    const InfoMatrixParams &r = infoMatrix->params;
    return r.chara;
}

void InfoMatrix_Update(InfoMatrix *infoMatrix)
{
    InfoMatrix_CallState(&infoMatrix->state, infoMatrix);
    {
        Pos2W p(0.0f, CurId(infoMatrix) * 21.0f);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, s_shar_32x32_00_3, (const Vec2 *)&p);
    }
    if (infoMatrix->openStep == 2 && infoMatrix->tab != 0) {
        InfoMatrixParams t = infoMatrix->params;
        float h = 55.0f;
        if (infoMatrix->tab == 3)
            h = 71.0f;
        Pos2W p(0.0f, h * t.slot);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, g_InfoMatrixSharCsr01Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, g_InfoMatrixShar32x3201Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, g_InfoMatrixSharCsr02Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, g_InfoMatrixShar32x3202Part, (const Vec2 *)&p);
    }
    Layout_Update(&infoMatrix->mainLayout);
    Layout_Update(&infoMatrix->layout);
    Layout_Update(&infoMatrix->tabLayout);
    Layout_Update(&infoMatrix->layout170);
    InfoMatrix_UpdatePulse(&infoMatrix->current);
    {
        LayoutColor c;
        c.word = 0;
        SetPartColors(&infoMatrix->indicator1240, c);
        SetPartColors(&infoMatrix->indicator12A0, c);
    }
    if (infoMatrix->openStep == 1) {
        float y = CurId(infoMatrix) * 21.0f;
        int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), s_shar_csr_00_2);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        p.y += y;
        Layout_SetAllPartOffsets(&infoMatrix->indicator1240, (const Vec2 *)&p);
        LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        SetPartColors(&infoMatrix->indicator1240, c);
    }
    InfoMatrixParams *sb = &infoMatrix->params;
    if (InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->surfaces860[i]);
        if (infoMatrix->openStep == 1) {
            int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), s_font_00);
            LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
            c.word = c.a << 24 | 0xF0F0F0;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
            p.x -= 8.0f;
            Pos2W q(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup00Part), (Vec2 *)&q);
            LayoutColor e = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup00Part);
            for (int i = 0; i < 8; i++) {
                int k = i;
                if (InfoMatrix_HasAnyGroup((unsigned int)&infoMatrix->groups[i], k)) {
                    LayoutColor d = e;
                    if (d.a >= 0xFF)
                        d.a = (int)infoMatrix->current.pulse;
                    Show(&infoMatrix->surfaces860[i]);
                    (*(Pos2W *)&infoMatrix->surfaces860[i].pos) = q;
                    SetAlpha(&infoMatrix->surfaces860[i], d);
                }
                int col = c.word;
                if (i == sb->chara)
                    col = Rgba(0x0D, 0x30, 0x48, c.a);
                const char *t = (const char *)InfoMatrix_GetCharaName(infoMatrix, k);
                if (!t)
                    t = (const char *)Chunk_Find(&infoMatrix->text, 0);
                Layout_DrawText(
                    &infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize, t, col, 0, 3);
                p.y += 21.0f;
                q.y += 21.0f;
            }
        }
        if (infoMatrix->tab == 0) {
            InfoMatrixParams t = infoMatrix->params;
            int id = t.chara;
            Pos2W v(-8.0f, 0.0f);
            LayoutColor c1 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[0], (const Vec2 *)&v, 0, 3,
                    c1.a << 24 | 0xF0F0F0, true);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 1, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[1], (const Vec2 *)&v, 0, 3,
                    c1.a << 24 | 0xF0F0F0, true);
            LayoutColor c2 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 2, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[2], (const Vec2 *)&v, 0, 3,
                    c2.a << 24 | 0xF0F0F0, true);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 3, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[3], (const Vec2 *)&v, 0, 3,
                    c2.a << 24 | 0xF0F0F0, true);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 6, id)) {
                const char *t = infoMatrix->lines[0];
                bool ruby = Text_HasRuby((char *)t);
                const char *nm = ruby ? g_InfoMatrixFont06Part : g_InfoMatrixFont03Part;
                Pos2W p(0.0f, 0.0f);
                Layout_GetPartPos(
                    &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), nm), (Vec2 *)&p);
                p.x += -8.0f;
                if (ruby)
                    p.y += -2.0f;
                LayoutColor c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, nm);
                c.r = c.g = c.b = 0xF0;
                Layout_DrawFormattedText(&infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize,
                    t, 0x100, c.word, 0, 3);
            } else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 7, id)) {
                const char *t = infoMatrix->lines[1];
                bool ruby = Text_HasRuby((char *)t);
                const char *nm = ruby ? g_InfoMatrixFont06Part : g_InfoMatrixFont03Part;
                Pos2W p(0.0f, 0.0f);
                Layout_GetPartPos(
                    &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), nm), (Vec2 *)&p);
                p.x += -8.0f;
                if (ruby)
                    p.y += -2.0f;
                LayoutColor c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, nm);
                c.r = c.g = c.b = 0xF0;
                Layout_DrawFormattedText(&infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize,
                    t, 0x100, c.word, 0, 3);
            }
            {
                LayoutColor c3 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part);
                c3.r = c3.g = c3.b = 0xF0;
                if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 8, id))
                    Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part,
                        (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->lines[2], (const Vec2 *)&v, 0x40, 3, c3.word,
                        true);
                else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 9, id))
                    Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part,
                        (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->lines[3], (const Vec2 *)&v, 0x40, 3, c3.word,
                        true);
            }
            {
                LayoutColor c4 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part);
                c4.r = c4.g = c4.b = 0xF0;
                if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 10, id))
                    Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part,
                        (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->lines[4], (const Vec2 *)&v, 0x40, 3, c4.word,
                        true);
                else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 11, id))
                    Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part,
                        (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->lines[5], (const Vec2 *)&v, 0x40, 3, c4.word,
                        true);
            }
        }
    }
    {
        int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), s_mtx_slt_02);
        LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->charaIcons[i]);
        for (int i = 0; i < 8; i++) {
            if (InfoMatrix_IsCharaKnown(infoMatrix, i) == 1)
                Surface_SetResource(&infoMatrix->charaIcons[i], g_InfoMatrixCharaImages[i]);
            else
                Surface_SetResource(&infoMatrix->charaIcons[i], 0x13D0071);
            Show(&infoMatrix->charaIcons[i]);
            int col = c.word;
            if (i == sb->chara)
                col = Rgba(0x0D, 0x30, 0x48, c.a);
            SetCol(&infoMatrix->charaIcons[i], col);
            (*(Pos2W *)&infoMatrix->charaIcons[i].pos) = p;
            p.y += 21.0f;
        }
    }
    {
        int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), s_mtx_no_01);
        LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->numbers[i]);
        for (int i = 0; i < 8; i++) {
            Show(&infoMatrix->numbers[i]);
            int col = c.word;
            if (i == sb->chara)
                col = Rgba(0x0D, 0x30, 0x48, c.a);
            SetCol(&infoMatrix->numbers[i], col);
            (*(Pos2W *)&infoMatrix->numbers[i].pos) = p;
            p.y += 21.0f;
        }
    }
    {
        LayoutColor c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxRank00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout,
            Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxRank00Part), (Vec2 *)&p);
        for (int i = 0; i < 5; i++) {
            (*(Pos2W *)&infoMatrix->icons[i].pos) = p;
            SetAlpha(&infoMatrix->icons[i], c);
            p.x += 59.0f;
        }
    }
    {
        LayoutColor c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxCls00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout,
            Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxCls00Part), (Vec2 *)&p);
        (*(Pos2W *)&infoMatrix->matrixIcon.pos) = p;
        SetAlpha(&infoMatrix->matrixIcon, c);
    }
    for (int i = 0; i < 13; i++)
        Hide(&infoMatrix->surfacesAE0[i]);
    if (infoMatrix->openStep == 2 && infoMatrix->tab == 0) {
        LayoutColor c;
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 4, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 5, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x15, (Vec2 *)&p);
            p.x -= 2.0f;
            LayoutColor d = Layout_GetPartColor(&infoMatrix->tabLayout, 0x15);
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            Show(&infoMatrix->surfacesAE0[0]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[0].pos) = p;
            SetAlpha(&infoMatrix->surfacesAE0[0], d);
        }
        c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup01Part);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 0, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 1, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup01Part), (Vec2 *)&p);
            p.y += 22.0f;
            Show(&infoMatrix->surfacesAE0[1]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[1].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[1], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 2, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 3, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup01Part), (Vec2 *)&p);
            Show(&infoMatrix->surfacesAE0[2]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[2].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[2], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 6, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 7, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup01Part), (Vec2 *)&p);
            p.y += 49.0f;
            Show(&infoMatrix->surfacesAE0[3]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[3].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[3], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 8, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 9, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 10, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 11, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup01Part), (Vec2 *)&p);
            p.y += 80.0f;
            Show(&infoMatrix->surfacesAE0[4]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[4].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[4], d);
        }
        Pos2W off(-2.0f, 1.0f);
        Pos2W arr[3];
        c = Layout_GetPartColor(&infoMatrix->tabLayout, 0x1A);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 16, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p += off;
            Show(&infoMatrix->surfacesAE0[5]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[5].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[5], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 17, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += 57.0f;
            p += off;
            Show(&infoMatrix->surfacesAE0[6]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[6].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[6], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 18, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += 114.0f;
            p += off;
            Show(&infoMatrix->surfacesAE0[7]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[7].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[7], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 19, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += 171.0f;
            p += off;
            Show(&infoMatrix->surfacesAE0[8]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[8].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[8], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 20, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += 228.0f;
            p += off;
            Show(&infoMatrix->surfacesAE0[9]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[9].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[9], d);
        }
        for (int i = 0; i < 3; i++) {
            arr[i].x = arr[i].y = 0.0f;
            int n = 0x30;
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x15 + i * 2, sb->chara) == 1)
                n = InfoMatrix_GetEntryState((InfoMatrix *)((signed char *)infoMatrix), i);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x16 + i * 2, sb->chara) == 1)
                n = InfoMatrix_GetEntryState((InfoMatrix *)((signed char *)infoMatrix), i);
            int a = -1;
            int b = 0;
            if (InfoMatrix_GetNameImage((int)infoMatrix, n, &a, &b))
                arr[i].x = (float)b;
        }
        Pos2W pos(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout,
            Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxSkill00Part), (Vec2 *)&pos);
        c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxSkill00Part);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 21, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            Show(&infoMatrix->surfacesAE0[10]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[10].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[10], d);
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 22, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            Show(&infoMatrix->surfacesAE0[10]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[10].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[10], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 23, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            p += arr[0];
            Show(&infoMatrix->surfacesAE0[11]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[11].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[11], d);
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 24, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            p += arr[0];
            Show(&infoMatrix->surfacesAE0[11]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[11].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[11], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 25, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            p += arr[0];
            p += arr[1];
            Show(&infoMatrix->surfacesAE0[12]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[12].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[12], d);
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 26, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            p += arr[0];
            p += arr[1];
            Show(&infoMatrix->surfacesAE0[12]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[12].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[12], d);
        }
    }
    if (InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        InfoMatrixParams *sd = &infoMatrix->params;
        const char *n1 = 0;
        bool b1 = false;
        const char *n2 = 0;
        bool b2 = false;
        const char *n3 = 0;
        bool b3 = false;
        InfoMatrix_GetTabNames(
            &infoMatrix->current, sd->chara, infoMatrix->tab, (char **)&n1, &b1, (char **)&n2, &b2, (char **)&n3, &b3);
        Pos2W p(0.0f, 0.0f);
        LayoutColor c;
        if (b1) {
            Layout_GetPartPos(
                &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), n1), (Vec2 *)&p);
            c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, n1);
            Show(&infoMatrix->surfacesFE0[0]);
            (*(Pos2W *)&infoMatrix->surfacesFE0[0].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesFE0[0], d);
        } else
            Hide(&infoMatrix->surfacesFE0[0]);
        if (b2) {
            Layout_GetPartPos(
                &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), n2), (Vec2 *)&p);
            c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, n2);
            Show(&infoMatrix->surfacesFE0[1]);
            (*(Pos2W *)&infoMatrix->surfacesFE0[1].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesFE0[1], d);
        } else
            Hide(&infoMatrix->surfacesFE0[1]);
        if (b3) {
            Layout_GetPartPos(
                &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), n3), (Vec2 *)&p);
            c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, n3);
            Show(&infoMatrix->surfacesFE0[2]);
            (*(Pos2W *)&infoMatrix->surfacesFE0[2].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesFE0[2], d);
        } else
            Hide(&infoMatrix->surfacesFE0[2]);
    }
    if (InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        InfoMatrixParams *sc = &infoMatrix->params;
        int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxSkill00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        for (int i = 0; i < 3; i++) {
            int n = 0x30;
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x15 + i * 2, sc->chara) == 1)
                n = InfoMatrix_GetEntryState((InfoMatrix *)((signed char *)infoMatrix), i);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x16 + i * 2, sc->chara) == 1)
                n = InfoMatrix_GetEntryState((InfoMatrix *)((signed char *)infoMatrix), i);
            int a = -1;
            int b = 0;
            if (InfoMatrix_GetNameImage((int)infoMatrix, n, &a, &b)) {
                (*(Pos2W *)&infoMatrix->surfaces1120[i].pos) = p;
                Surface_SetResource(&infoMatrix->surfaces1120[i], a);
                SetAlpha(&infoMatrix->surfaces1120[i], c);
                Show(&infoMatrix->surfaces1120[i]);
                p.x += (float)b;
            } else
                Hide(&infoMatrix->surfaces1120[i]);
        }
    }
    MenuIndicator_Update(&infoMatrix->indicator1240);
    MenuIndicator_Update(&infoMatrix->indicator12A0);
    if (sb->finished == 1)
        InfoMatrix_Close();
}
