#include "game/layout.h"
#include "game/osioki.h"
#include "game/part_id.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"

extern "C" {
extern const char s_os_hp_00[1], s_sg_bg[1], s_bg_00[1], Osioki_UpdateMain_method[1];
extern const char *g_LayoutHidden;
void Osioki_SetState(void *, const char *, int);

void Osioki_UpdateOpen(Osioki *osioki)
{
    OsiokiParams info = osioki->params;
    switch (osioki->state.phase) {
    case 0:
        Layout_Setup(&osioki->startLayout, 0x432, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->selectLayout, 0x433, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->cursorLayout, 0x434, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->filterLayout, 0x435, 0x433, 0x294, 0, 1);
        Layout_Setup(&osioki->charaLayout, 0x436, 0x433, 0x295, 0, 1);
        Layout_Setup(&osioki->sgLayout, 0x42C, 0x42C, 0x265, 0, 1);
        Layout_Setup(&osioki->hpLayout, 0x437, 0x433, 0x294, 0, 1);
        Layout_ShowPartNamed(&osioki->hpLayout, s_os_hp_00, 0);
        PartId a[1] = {{s_sg_bg, 0x134000C}};
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(&osioki->charaLayout, a[i].name, a[i].id);
        PartId b[1] = {{s_bg_00, 0x134000C}};
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(&osioki->filterLayout, b[i].name, b[i].id);
        Layout_SetFlags(&osioki->startLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->charaLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->hpLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(&osioki->filterLayout, 11, 0, 0);
        Layout_PlayMotion(&osioki->sgLayout, 5, 0, 0);
        Osioki_SetPhase(&osioki->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&osioki->sgLayout))
            Osioki_SetState(((char *)&osioki->state), Osioki_UpdateMain_method, 0);
        break;
    }
}
}
