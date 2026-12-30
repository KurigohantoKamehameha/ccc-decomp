#include "game/var_funcs.h"
#include "game/layout_funcs.h"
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

extern const ScreenStateFunc DungeonSelect_UpdateIntro_method;
extern const ScreenStateFunc DungeonSelect_UpdateSelect_method;
extern const ScreenStateFunc DungeonSelect_UpdateOpen_method;
extern const char *g_DungeonSelectCursorPart, *g_DungeonSelectStartPart, *g_DungeonSelectGoalPart,
    *g_DungeonSelectGoalParts[3];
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
        Layout_SetPartOffsetNamed(&dungeonSelect->main, g_DungeonSelectCursorPart, (const Vec2 *)&pos);
        unsigned int ca = 0xFFD1DB29, cb = 0xFF4C4C06;
        Layout_SetPartRgbNamed(&dungeonSelect->main, g_DungeonSelectStartPart, *(LayoutColor *)(sel.b ? &ca : &cb));
        Layout_SetPartRgbNamed(&dungeonSelect->main, g_DungeonSelectGoalPart, *(LayoutColor *)(sel.b == 0 ? &ca : &cb));
        bool on = DungeonSelect_IsFloorCleared(dungeonSelect, sel.a);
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
        bool show = 0;
        const char *txt = (const char *)DungeonSelect_GetFloorName(dungeonSelect, sel.a);
        if (Var_Get(VAR_STORY_PROGRESS) < 0x46A)
            txt = 0;
        if (txt) {
            Pt p;
            p.x = 0.0f;
            p.y = 0.0f;
            Vec2WA *pp = &p;
            int id = Layout_FindPart((Layout *)(&dungeonSelect->main), "sent_font");
            Layout_GetPartPos(&dungeonSelect->main, id, (Vec2 *)pp);
            V2 t;
            V2 *pt = &t;
            t.x = p.x;
            t.y = p.y;
            int m = Text_Measure(txt, (int)size.x, -1);
            t.x -= m;
            t.x += size.x;
            t.y += size.y * 0.5f;
            LayoutColor k = Layout_GetPartColorNamed(&dungeonSelect->main, "sent_font");
            Layout_DrawText(&dungeonSelect->main, (const Vec2 *)&t, (const Vec2 *)&size, txt, k.word, 0, 3);
            show = 1;
        }
        Layout_ShowPartNamed(&dungeonSelect->main, "sentinel", show);
        Layout_ShowPartNamed(&dungeonSelect->main, "sent_font", show);
        Layout_Draw(&dungeonSelect->background);
        Layout_Draw(&dungeonSelect->main);
        {
            int id = Layout_FindPart((Layout *)(&dungeonSelect->main), "point_select01");
            Vec2WA q;
            q.x = 0.0f;
            q.y = 0.0f;
            Layout_GetPartPos(&dungeonSelect->main, id, (Vec2 *)&q);
            q.y += sel.b * 19.0f;
            LayoutColor c = Layout_GetPartColorNamed(&dungeonSelect->main, g_DungeonSelectCursorPart);
            c.b = 0xFF;
            c.g = 0xFF;
            c.r = 0xFF;
            (*(Vec2WA *)&dungeonSelect->popup.pos) = q;
            LayoutColor e = c;
            LayoutColor d;
            d.word = e.word;
            for (int i = 0; i < dungeonSelect->popup.partCount; i++)
                Layout_SetPartColor(&dungeonSelect->popup, i, d);
        }
        MenuIndicator_Draw((Layout *)&dungeonSelect->popup);
    }
}
