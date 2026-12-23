#include "game/layout.h"

extern int D_08A28880[6], Layout_FindPart(void *, int);
extern void Layout_ResetParts(Layout *), func_088B7804(void *, int, int), func_088B7868(void *, int, int),
    func_088B78D0(void *, int, int);
void func_08875C20(char *s)
{
    Layout *l = s + 0x50;
    Layout_ResetParts(l);
    char *control = s + 0x900;
    if (((int *)control)[4] == 1) {
        int *ids = D_08A28880;
        int id = D_08A28880[0], a = Layout_FindPart(l, ids[1]), b = Layout_FindPart(l, id);
        func_088B7804(l, a, b);
        id = ids[2];
        a = Layout_FindPart(l, ids[3]);
        b = Layout_FindPart(l, id);
        func_088B7804(l, a, b);
        id = ids[4];
        a = Layout_FindPart(l, ids[5]);
        b = Layout_FindPart(l, id);
        func_088B7868(l, a, b);
        id = ids[4];
        a = Layout_FindPart(l, ids[5]);
        b = Layout_FindPart(l, id);
        func_088B78D0(l, a, b);
    }
}
