#include "game/layout.h"

typedef struct { char p[0x10]; Layout lay; Layout ind; char padD0[0x10]; void *items[6]; int fF8, kind, ready, f104, f108, f10C; float f110; char q[0xD]; unsigned char b121; } S;
extern int g_GameState;
extern int g_LayoutHidden;
extern const char D_089B4E00[1], D_089B4E10[1], D_089B4E20[1], D_089B4E30[1], D_089B4E40[1], D_089B4E50[1], D_089B4DA0[1];
extern void Layout_Setup(Layout *, int, int, int, int, int);
extern void Layout_SetPartNamed(Layout *, const char *, int);
extern void Layout_ShowPartNamed(Layout *, const char *, int);
extern void MenuIndicator_Init(void *);
extern void Layout_ClearFlags(Layout *, int);
extern void Layout_SetFlags(Layout *, int);
void PopupDialog_SetText(S *s, void *item, int index)
{
    if (item && index >= 0 && index < 6) {
        s->items[index] = item;
        if (!s->ready) {
            Layout_Setup(&s->lay, 0x41E, 0x41E, -1, 0, 0);
            Layout_SetPartNamed(&s->lay, D_089B4E00, 0x134000C);
            Layout_SetPartNamed(&s->lay, D_089B4E10, 0x1340056);
            Layout_SetPartNamed(&s->lay, D_089B4E20, 0x134000C);
            Layout_SetPartNamed(&s->lay, D_089B4E30, 0x134000C);
            Layout_SetPartNamed(&s->lay, D_089B4E40, 0x1340056);
            Layout_SetPartNamed(&s->lay, D_089B4E50, 0x134000C);
            Layout_ShowPartNamed(&s->lay, D_089B4DA0, 0);
            if (s->kind == 3 || s->kind == 4 || s->kind == 5 || s->kind == 6)
                MenuIndicator_Init(&s->ind);
            s->b121 = 0;
            s->ready = 1;
            s->f104 = s->kind == 3 || s->kind == 5 ? 0 : 1;
            s->f110 = 0.05f;
            if (!s->fF8)
                g_GameState = 1;
        }
        if (s->kind == 3 || s->kind == 4 || s->kind == 5 || s->kind == 6)
            Layout_ClearFlags(&s->ind, g_LayoutHidden);
        else
            Layout_SetFlags(&s->ind, g_LayoutHidden);
    }
}
