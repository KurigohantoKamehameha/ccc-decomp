#include "game/funcs.h"
#include "game/layout.h"
typedef struct S { Layout l[3]; } S;
void LayoutSet_Release(S *s)
{
    int i;
    for (i = 2; i >= 0; i--) Layout_Release(&s->l[i]);
}
