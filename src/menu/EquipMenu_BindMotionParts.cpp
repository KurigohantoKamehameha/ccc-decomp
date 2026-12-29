#include "game/layout.h"
#include "game/equip_menu_funcs.h"

extern "C" {
extern int g_EquipMotionParts[6], Layout_FindPart(void *, int);
extern void Layout_ResetParts(Layout *);
extern void Layout_BindSwapX(void *, int, int);
extern void Layout_BindSwapMatrix(void *, int, int);
extern void Layout_BindSwapAlpha(void *, int, int);

void EquipMenu_BindMotionParts(char *s)
{
    Layout *layout = (Layout *)(s + 0x50);
    Layout_ResetParts(layout);
    char *control = s + 0x900;
    if (((int *)control)[4] == 1) {
        int *ids = g_EquipMotionParts;
        int id = g_EquipMotionParts[0], a = Layout_FindPart(layout, ids[1]), b = Layout_FindPart(layout, id);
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
