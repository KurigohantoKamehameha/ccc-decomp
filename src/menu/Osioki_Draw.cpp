#include "game/screen_state.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/osioki.h"
#include "game/chunk_funcs.h"
#include "game/osioki_funcs.h"
#include "game/layout_globals.h"
#include "game/osioki_globals.h"
extern "C" {
struct __attribute__((aligned(16))) VZ : Vec2WA {
    VZ()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

extern const char s_list_add02_01[1], s_list_add02_02[1], s_cursor00[1];
extern const ScreenStateFunc Osioki_UpdateOpen_method;
extern const ScreenStateFunc Osioki_UpdateMain_method;
extern const ScreenStateFunc Osioki_UpdateClose_method;
extern const char *g_OsiokiListFont00Part, *g_OsiokiListFont01Part, *g_OsiokiListFont02Part, *g_OsiokiListFont00Part2;
void Layout_Draw(Layout *);
void Layout_ShowPartNamed(Layout *, const char *, bool);
bool Layout_HasFlags(Layout *, int);
void Layout_GetPartPos(Layout *, int, Vec2WA *);
LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
void Layout_DrawText(Layout *, Vec2WA *, Vec2WA *, const char *, LayoutColor, int, int);
void Layout_SetPartColor(Layout *, int, LayoutColor);
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);

void Osioki_Draw(Osioki *osioki)
{
    OsiokiParams prev(g_Osioki->params);
    if (Osioki_IsState(&osioki->state, Osioki_UpdateOpen_method) ||
        Osioki_IsState(&osioki->state, Osioki_UpdateMain_method) ||
        Osioki_IsState(&osioki->state, Osioki_UpdateClose_method)) {
        OsiokiParams cur(osioki->params);
        int which = cur.cursor;
        Layout_Draw(&osioki->sgLayout);
        Layout_Draw(&osioki->charaLayout);
        Layout_Draw(&osioki->filterLayout);
        Layout *layout = &osioki->selectLayout;
        Layout_ShowPartNamed(layout, s_list_add02_01, which == 0);
        Layout_ShowPartNamed(layout, s_list_add02_02, which == 1);
        Layout_Draw(layout);
        if (!Layout_HasFlags(layout, g_LayoutHidden)) {
            if (osioki->mode == 4) {
                VZ p;
                Layout_GetPartPos(layout, Layout_FindPart(layout, g_OsiokiListFont00Part), &p);
                p.y += g_LayoutTextScale.y * 0.5f;
                LayoutColor c = Layout_GetPartColorNamed(layout, g_OsiokiListFont00Part);
                int id = osioki->charaId * 13;
                const char *t = (const char *)Chunk_Find(((char *)&osioki->text), id);
                if (t)
                    Layout_DrawText(layout, &p, (Vec2WA *)&g_LayoutTextScale, t, c, 0, 3);
            } else if (osioki->mode == 5 || osioki->mode == 6 || osioki->mode == 7 || osioki->mode == 8 ||
                       osioki->mode == 13 || osioki->mode == 14) {
                if (osioki->modeStep == 0) {
                    int a = 1, b = 2;
                    if (osioki->mode == 6) {
                        a = 3;
                        b = 4;
                    } else if (osioki->mode == 7) {
                        a = 5;
                        b = 6;
                    } else if (osioki->mode == 8) {
                        a = 7;
                        b = 8;
                    } else if (osioki->mode == 13) {
                        a = 9;
                        b = 10;
                    } else if (osioki->mode == 14) {
                        a = 11;
                        b = 12;
                    }
                    VZ p;
                    Layout_GetPartPos(layout, Layout_FindPart(layout, g_OsiokiListFont01Part), &p);
                    p.y += g_LayoutTextScale.y * 0.5f;
                    LayoutColor c = Layout_GetPartColorNamed(layout, g_OsiokiListFont01Part);
                    if (which == 0) {
                        c.rgba[0] = 0x4C;
                        c.rgba[1] = 6;
                        c.rgba[2] = 6;
                    }
                    const char *t = (const char *)Chunk_Find(((char *)&osioki->text), osioki->charaId * 13 + a);
                    if (t)
                        Layout_DrawText(layout, &p, (Vec2WA *)&g_LayoutTextScale, t, c, 0, 3);
                    {
                        VZ p;
                        Layout_GetPartPos(layout, Layout_FindPart(layout, g_OsiokiListFont02Part), &p);
                        p.y += g_LayoutTextScale.y * 0.5f;
                        LayoutColor c = Layout_GetPartColorNamed(layout, g_OsiokiListFont02Part);
                        if (which == 1) {
                            c.rgba[0] = 0x4C;
                            c.rgba[1] = 6;
                            c.rgba[2] = 6;
                        }
                        const char *t = (const char *)Chunk_Find(((char *)&osioki->text), osioki->charaId * 13 + b);
                        if (t)
                            Layout_DrawText(layout, &p, (Vec2WA *)&g_LayoutTextScale, t, c, 0, 3);
                    }
                } else {
                    VZ p;
                    Layout_GetPartPos(layout, Layout_FindPart(layout, g_OsiokiListFont00Part2), &p);
                    p.y += g_LayoutTextScale.y * 0.5f;
                    LayoutColor c = Layout_GetPartColorNamed(layout, g_OsiokiListFont00Part2);
                    int k = 1;
                    if (osioki->mode == 6)
                        k = 3;
                    else if (osioki->mode == 7)
                        k = 5;
                    else if (osioki->mode == 8)
                        k = 7;
                    else if (osioki->mode == 13)
                        k = 9;
                    else if (osioki->mode == 14)
                        k = 11;
                    const char *t = (const char *)Chunk_Find(((char *)&osioki->text), osioki->charaId * 13 + k);
                    if (t)
                        Layout_DrawText(layout, &p, (Vec2WA *)&g_LayoutTextScale, t, c, 0, 3);
                }
            }
            LayoutColor cc = Layout_GetPartColorNamed(layout, s_cursor00);
            int n = osioki->cursorLayout.partCount;
            for (int i = 0; i < n; i++)
                Layout_SetPartColor(&osioki->cursorLayout, i, cc);
            *(Vec2WA *)&osioki->cursorLayout.pos = osioki->offset;
            Layout_Draw(&osioki->cursorLayout);
        }
        Layout_Draw(&osioki->hpLayout);
        Layout_Draw(&osioki->startLayout);
    }
}
