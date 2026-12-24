#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/sg.h"

extern "C" {
typedef struct P {
    int a;
    int b;
} P;

extern P D_089B9518[1];
int IntRing_Get(void *, int *, unsigned int);
void Sg_BuildRings(void *);

void Sg_RefreshListParts(Sg *sg)
{
    int new_var;
    unsigned int i;
    for (i = 0; i < 10; i++) {
        int v = -1;
        if (IntRing_Get((char *)&sg->rings[2], &v, i)) {
            new_var = D_089B9518[i].a;
            Layout_SetPartNamed((Layout *)((char *)&sg->layout), new_var, v);
        }
    }

    Sg_BuildRings(sg);
}
}
