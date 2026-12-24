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
void Osioki_UpdateOpen(Osioki *osioki)
{
    OsiokiParams info = osioki->params;
    switch (osioki->state.phase) {
    case 0:
        Layout_Setup(((char *)&osioki->startLayout), 0x432, 0x433, 0x294, 0, 1);
        Layout_Setup(((char *)&osioki->selectLayout), 0x433, 0x433, 0x294, 0, 1);
        Layout_Setup(((char *)&osioki->cursorLayout), 0x434, 0x433, 0x294, 0, 1);
        Layout_Setup(((char *)&osioki->filterLayout), 0x435, 0x433, 0x294, 0, 1);
        Layout_Setup(((char *)&osioki->charaLayout), 0x436, 0x433, 0x295, 0, 1);
        Layout_Setup(((char *)&osioki->sgLayout), 0x42C, 0x42C, 0x265, 0, 1);
        Layout_Setup(((char *)&osioki->hpLayout), 0x437, 0x433, 0x294, 0, 1);
        Layout_ShowPartNamed(((char *)&osioki->hpLayout), s_os_hp_00, 0);
        Named a[1] = { { s_sg_bg, 0x134000C } };
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(((char *)&osioki->charaLayout), a[i].name, a[i].id);
        Named b[1] = { { s_bg_00, 0x134000C } };
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(((char *)&osioki->filterLayout), b[i].name, b[i].id);
        Layout_SetFlags(((char *)&osioki->startLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->cursorLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->charaLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->hpLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->filterLayout), g_LayoutHidden);
        Layout_PlayMotion(((char *)&osioki->filterLayout), 11, 0, 0);
        Layout_PlayMotion(((char *)&osioki->sgLayout), 5, 0, 0);
        Osioki_SetPhase(((char *)&osioki->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop(((char *)&osioki->sgLayout)))
            Osioki_SetState(((char *)&osioki->state), Osioki_UpdateMain_method, 0);
        break;
    }
}
}
