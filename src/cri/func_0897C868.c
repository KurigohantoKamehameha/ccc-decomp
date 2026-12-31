#include "game/ref.h"

typedef struct { int f0; REF(void) f4; char pad[0x5F]; char f67; } S;
extern void *func_0897C704(S *p) __attribute__((pure));
extern int func_0897D430(S *p, int a, void *b);
void func_0897C868(S *p)
{
    void *r;
    p->f67 = 1;
    r = func_0897C704(p);
    if (r != 0) func_0897D430(p, p->f0, r);
}
