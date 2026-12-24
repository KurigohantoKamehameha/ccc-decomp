#include "game/layout.h"
#include "game/osioki.h"
struct Named { const char *name; int id; };

extern "C" {
extern const char s_os_hp_00[1], s_sg_bg[1], s_bg_00[1], Osioki_UpdateMain_method[1];
extern const char *g_LayoutHidden;
void Layout_Setup(void *, int, int, int, int, int);
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_SetFlags(void *, const char *);
void Layout_PlayMotion(void *, int, int, int);
void Osioki_SetPhase(void *, int);
int Layout_IsMotionStop(void *);
void Osioki_SetState(void *, const char *, int);
void Osioki_UpdateOpen(Osioki *s)
{
    OsiokiParams info = s->params;
    switch (s->state.phase) {
    case 0:
        Layout_Setup(((char *)&s->startLayout), 0x432, 0x433, 0x294, 0, 1);
        Layout_Setup(((char *)&s->selectLayout), 0x433, 0x433, 0x294, 0, 1);
        Layout_Setup(((char *)&s->cursorLayout), 0x434, 0x433, 0x294, 0, 1);
        Layout_Setup(((char *)&s->filterLayout), 0x435, 0x433, 0x294, 0, 1);
        Layout_Setup(((char *)&s->charaLayout), 0x436, 0x433, 0x295, 0, 1);
        Layout_Setup(((char *)&s->sgLayout), 0x42C, 0x42C, 0x265, 0, 1);
        Layout_Setup(((char *)&s->hpLayout), 0x437, 0x433, 0x294, 0, 1);
        Layout_ShowPartNamed(((char *)&s->hpLayout), s_os_hp_00, 0);
        Named a[1] = { { s_sg_bg, 0x134000C } };
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(((char *)&s->charaLayout), a[i].name, a[i].id);
        Named b[1] = { { s_bg_00, 0x134000C } };
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(((char *)&s->filterLayout), b[i].name, b[i].id);
        Layout_SetFlags(((char *)&s->startLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->cursorLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->charaLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->hpLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->filterLayout), g_LayoutHidden);
        Layout_PlayMotion(((char *)&s->filterLayout), 11, 0, 0);
        Layout_PlayMotion(((char *)&s->sgLayout), 5, 0, 0);
        Osioki_SetPhase(((char *)&s->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop(((char *)&s->sgLayout)))
            Osioki_SetState(((char *)&s->state), Osioki_UpdateMain_method, 0);
        break;
    }
}
}
