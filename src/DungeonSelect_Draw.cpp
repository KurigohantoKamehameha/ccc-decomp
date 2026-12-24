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

struct Item {
    char p0[0x88];
    int count;
};

struct DungeonSelect {
    char p0[0x50];
    Layout bg;
    Layout main;
    char state[0x14];
    Sel sel;
    char p130[0x24];
    int n;
    char p158[0x18];
    Vec2WA pos;
    char p180[0x10];
    char popup[0x130];
    char anim[1];
};

extern const ScreenStateFunc DungeonSelect_UpdateIntro_method;
extern const ScreenStateFunc DungeonSelect_UpdateSelect_method;
extern const ScreenStateFunc DungeonSelect_UpdateOpen_method;
extern const char D_089BCA50[1], D_089BCA5C[1], D_089BCA68[1], D_089BCA74[1], D_089BCA80[1];
extern const char *D_08A29504, *D_08A29508, *D_08A2950C, *D_08A29510[3];
void Layout_SetPartOffsetNamed(void *, const char *, void *);
void Layout_SetPartRgbNamed(void *, const char *, unsigned int);
Item *DungeonSelect_GetFloor(DungeonSelect *, int);
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_SetPartNamed(void *, const char *, int);
int Var_Get(int);
void Layout_GetPartPos(void *, int, void *);
U Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, void *, void *, const char *, unsigned int, int, int);
void Layout_Draw(void *);
void Layout_SetPartColor(void *, int, unsigned int);
}

static inline void Digit(Layout *l, const char *n, int d)
{
    Layout_SetPartNamed(l, n, 0x1340016 + d);
}

void DungeonSelect_Draw(DungeonSelect *dungeonSelect)
{
    if (DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateIntro_method) ||
        DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateSelect_method) ||
        DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateOpen_method)) {
        Sel sel;
        Sel *ps = &sel;
        sel.a = dungeonSelect->sel.a;
        sel.b = dungeonSelect->sel.b;
        sel.c = dungeonSelect->sel.c;
        FadeRect_Draw((FadeRect *)dungeonSelect->anim);
        PopupDialog_Draw((PopupDialog *)dungeonSelect->popup);
        V2 pos;
        V2 *pp = &pos;
        pos.x = pos.y = 0.0f;
        pos.y += sel.b * 19.0f;
        Layout_SetPartOffsetNamed(&dungeonSelect->main, D_08A29504, &pos);
        unsigned int ca = 0xFFD1DB29, cb = 0xFF4C4C06;
        Layout_SetPartRgbNamed(&dungeonSelect->main, D_08A29508, *(sel.b ? &ca : &cb));
        Layout_SetPartRgbNamed(&dungeonSelect->main, D_08A2950C, *(sel.b == 0 ? &ca : &cb));
        int on = DungeonSelect_IsFloorCleared(dungeonSelect, sel.a);
        for (unsigned int i = 0; i < 3; i++)
            Layout_ShowPartNamed(&dungeonSelect->main, D_08A29510[i], on);
        Item *it = DungeonSelect_GetFloor(dungeonSelect, sel.a);
        if (it) {
            int n = it->count;
            if (n >= 100)
                n = 99;
            Digit(&dungeonSelect->main, D_089BCA50, n / 10);
            Digit(&dungeonSelect->main, D_089BCA5C, n % 10);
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
            int id = Layout_FindPart(&dungeonSelect->main, (int)D_089BCA68);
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
            k.u = Layout_GetPartColorNamed(&dungeonSelect->main, D_089BCA68).u;
            Layout_DrawText(&dungeonSelect->main, &t, &size, txt, k.u, 0, 3);
            show = 1;
        }
        Layout_ShowPartNamed(&dungeonSelect->main, D_089BCA74, show);
        Layout_ShowPartNamed(&dungeonSelect->main, D_089BCA68, show);
        Layout_Draw(&dungeonSelect->bg);
        Layout_Draw(&dungeonSelect->main);
        {
            int id = Layout_FindPart(&dungeonSelect->main, (int)D_089BCA80);
            Vec2WA q;
            q.x = 0.0f;
            q.y = 0.0f;
            Layout_GetPartPos(&dungeonSelect->main, id, &q);
            q.y += sel.b * 19.0f;
            Rgba c = Layout_GetPartColorNamed(&dungeonSelect->main, D_08A29504).c;
            c.b = 0xFF;
            c.g = 0xFF;
            c.r = 0xFF;
            dungeonSelect->pos = q;
            Rgba e = c;
            U d;
            d.c = e;
            for (int i = 0; i < dungeonSelect->n; i++)
                Layout_SetPartColor(dungeonSelect->p130, i, d.u);
        }
        MenuIndicator_Draw((Layout *)dungeonSelect->p130);
    }
}
