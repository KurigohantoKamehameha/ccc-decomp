#include "game/dungeon_select.h"
#include "game/color.h"
#include "game/screen_state.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/dungeon_select_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/selection_parts.h"
#include "game/text_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/story_vars.h"

extern "C" {
typedef Vec2WA V2;
typedef Vec2WA Pt;

struct Sel {
    int a, b;
    unsigned char c;
};

union U {
    Rgba c;
    unsigned int u;
};

extern const ScreenStateFunc DungeonSelect_UpdateIntro_method;
extern const ScreenStateFunc DungeonSelect_UpdateSelect_method;
extern const ScreenStateFunc DungeonSelect_UpdateOpen_method;
extern const char *g_DungeonSelectCursorPart, *g_DungeonSelectStartPart, *g_DungeonSelectGoalPart,
    *g_DungeonSelectGoalParts[3];
int Layout_SetPartOffsetNamed(void *, const char *, void *);
void Layout_SetPartRgbNamed(void *, const char *, unsigned int);
void Layout_ShowPartNamed(void *, const char *, int);
int Layout_SetPartNamed(void *, const char *, int);
int Var_Get(int);
void Layout_GetPartPos(void *, int, void *);
U Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, void *, void *, const char *, unsigned int, int, int);
void Layout_Draw(void *);
void Layout_SetPartColor(void *, int, unsigned int);
}

static inline void Digit(Layout *layout, const char *n, int d)
{
    Layout_SetPartNamed(layout, n, 0x1340016 + d);
}

void DungeonSelect_Draw(DungeonSelect *dungeonSelect)
{
    if (DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateIntro_method) ||
        DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateSelect_method) ||
        DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateOpen_method)) {
        Sel sel;
        Sel *ps = &sel;
        sel.a = dungeonSelect->cursor;
        sel.b = dungeonSelect->choice;
        sel.c = dungeonSelect->finished;
        FadeRect_Draw((FadeRect *)dungeonSelect->fade);
        PopupDialog_Draw((PopupDialog *)dungeonSelect->dialog);
        V2 pos;
        V2 *pp = &pos;
        pos.x = pos.y = 0.0f;
        pos.y += sel.b * 19.0f;
        Layout_SetPartOffsetNamed(&dungeonSelect->main, g_DungeonSelectCursorPart, &pos);
        unsigned int ca = 0xFFD1DB29, cb = 0xFF4C4C06;
        Layout_SetPartRgbNamed(&dungeonSelect->main, g_DungeonSelectStartPart, *(sel.b ? &ca : &cb));
        Layout_SetPartRgbNamed(&dungeonSelect->main, g_DungeonSelectGoalPart, *(sel.b == 0 ? &ca : &cb));
        int on = DungeonSelect_IsFloorCleared(dungeonSelect, sel.a);
        for (unsigned int i = 0; i < 3; i++)
            Layout_ShowPartNamed(&dungeonSelect->main, g_DungeonSelectGoalParts[i], on);
        DungeonFloor *it = DungeonSelect_GetFloor(dungeonSelect, sel.a);
        if (it) {
            int n = it->fanCount;
            if (n >= 100)
                n = 99;
            Digit(&dungeonSelect->main, "dun_lv01", n / 10);
            Digit(&dungeonSelect->main, "dun_lv00", n % 10);
        }
        V2 size;
        V2 *psz = &size;
        size.x = 15.0f;
        size.y = 15.0f;
        int show = 0;
        const char *txt = (const char *)DungeonSelect_GetFloorName(dungeonSelect, sel.a);
        if (Var_Get(VAR_STORY_PROGRESS) < 0x46A)
            txt = 0;
        if (txt) {
            Pt p;
            p.x = 0.0f;
            p.y = 0.0f;
            Vec2WA *pp = &p;
            int id = Layout_FindPart(&dungeonSelect->main, (int)"sent_font");
            Layout_GetPartPos(&dungeonSelect->main, id, pp);
            V2 t;
            V2 *pt = &t;
            t.x = p.x;
            t.y = p.y;
            int m = Text_Measure(txt, (int)size.x, -1);
            t.x -= m;
            t.x += size.x;
            t.y += size.y * 0.5f;
            U k;
            k.u = Layout_GetPartColorNamed(&dungeonSelect->main, "sent_font").u;
            Layout_DrawText(&dungeonSelect->main, &t, &size, txt, k.u, 0, 3);
            show = 1;
        }
        Layout_ShowPartNamed(&dungeonSelect->main, "sentinel", show);
        Layout_ShowPartNamed(&dungeonSelect->main, "sent_font", show);
        Layout_Draw(&dungeonSelect->background);
        Layout_Draw(&dungeonSelect->main);
        {
            int id = Layout_FindPart(&dungeonSelect->main, (int)"point_select01");
            Vec2WA q;
            q.x = 0.0f;
            q.y = 0.0f;
            Layout_GetPartPos(&dungeonSelect->main, id, &q);
            q.y += sel.b * 19.0f;
            Rgba c = Layout_GetPartColorNamed(&dungeonSelect->main, g_DungeonSelectCursorPart).c;
            c.b = 0xFF;
            c.g = 0xFF;
            c.r = 0xFF;
            (*(Vec2WA *)&dungeonSelect->popup.pos) = q;
            Rgba e = c;
            U d;
            d.c = e;
            for (int i = 0; i < dungeonSelect->popup.partCount; i++)
                Layout_SetPartColor(((char *)&dungeonSelect->popup), i, d.u);
        }
        MenuIndicator_Draw((Layout *)((char *)&dungeonSelect->popup));
    }
}
