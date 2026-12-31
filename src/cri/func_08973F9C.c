#include "game/ref.h"

typedef struct { int a, b; } Pair;
extern REF(Pair) D_08AF0F70; extern int D_08AF0F74;
Pair *func_08973F9C(int index)
{
    int n = D_08AF0F74 - index; Pair *p = D_08AF0F70 + D_08AF0F74;
    { int i; for (i = D_08AF0F74 - index; i > 0; i--) { p->a = p[-1].a; p->b = p[-1].b; --p; } return p; }
}

