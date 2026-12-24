#include "game/layout.h"

extern "C" {
extern int g_EquipMotionParts[6], Layout_FindPart(void *, int);
extern void Layout_ResetParts(Layout *), Layout_BindSwapX(void *, int, int), Layout_BindSwapMatrix(void *, int, int),
    Layout_BindSwapAlpha(void *, int, int);

void EquipMenu_BindMotionParts(char *s)
{
    Layout *l = (Layout *)(s + 0x50);
    Layout_ResetParts(l);
    char *control = s + 0x900;
    if (((int *)control)[4] == 1) {
        int *ids = g_EquipMotionParts;
        int id = g_EquipMotionParts[0], a = Layout_FindPart(l, ids[1]), b = Layout_FindPart(l, id);
        Layout_BindSwapX(l, a, b);
        id = ids[2];
        a = Layout_FindPart(l, ids[3]);
        b = Layout_FindPart(l, id);
        Layout_BindSwapX(l, a, b);
        id = ids[4];
        a = Layout_FindPart(l, ids[5]);
        b = Layout_FindPart(l, id);
        Layout_BindSwapMatrix(l, a, b);
        id = ids[4];
        a = Layout_FindPart(l, ids[5]);
        b = Layout_FindPart(l, id);
        Layout_BindSwapAlpha(l, a, b);
    }
}
}
