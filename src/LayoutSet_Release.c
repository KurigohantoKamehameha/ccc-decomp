#include "game/funcs.h"
typedef struct Layout { char b[0x60]; } Layout;
typedef struct S { Layout l[3]; } S;
void LayoutSet_Release(S *s)
{
    int i;
    for (i = 2; i >= 0; i--) Layout_Release(&s->l[i]);
}
