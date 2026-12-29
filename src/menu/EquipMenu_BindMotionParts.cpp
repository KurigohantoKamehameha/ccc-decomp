#include "game/layout_funcs.h"
#include "game/equip_menu.h"
#include "game/layout.h"
#include "game/equip_menu_funcs.h"

extern "C" {
extern const char *g_EquipMotionParts[6];

void EquipMenu_BindMotionParts(EquipMenu *menu)
{
    Layout *layout = &menu->layout;
    Layout_ResetParts(layout);
    EquipMenuParams *params = &menu->params;
    if (params->slot == 1) {
        const char **ids = g_EquipMotionParts;
        const char *id = g_EquipMotionParts[0];
        int a = Layout_FindPart(layout, ids[1]), b = Layout_FindPart(layout, id);
        Layout_BindSwapX(layout, a, b);
        id = ids[2];
        a = Layout_FindPart(layout, ids[3]);
        b = Layout_FindPart(layout, id);
        Layout_BindSwapX(layout, a, b);
        id = ids[4];
        a = Layout_FindPart(layout, ids[5]);
        b = Layout_FindPart(layout, id);
        Layout_BindSwapMatrix(layout, a, b);
        id = ids[4];
        a = Layout_FindPart(layout, ids[5]);
        b = Layout_FindPart(layout, id);
        Layout_BindSwapAlpha(layout, a, b);
    }
}
}
