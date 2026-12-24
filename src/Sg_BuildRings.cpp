#include "game/sg.h"
#include "game/int_ring_funcs.h"
#include "game/sg_funcs.h"

void Sg_BuildRings(Sg *sg)
{
    int n, k;
    Sg_GetServantImage(sg);
    IntRing_Clear(((char *)&sg->rings));
    IntRing_NewOrFail((IntRing *)&sg->rings, 9);
    for (int i = 0; i < 9; i++) {
        int id = 0x2580001;
        IntRing_Set((IntRing *)&sg->rings, &id, i);
    }
    n = sg->entryCount;
    k = 0;
    for (int i = 0; i < n; i++) {
        int id = sg->entryImages[i];
        if (id == 0x2580018) {
            IntRing_Set((IntRing *)&sg->rings, &id, 0);
        } else {
            IntRing_Set((IntRing *)&sg->rings, &id, 8 - k);
            k++;
        }
    }
    IntRing_Clear(((char *)&sg->rings[1]));
    IntRing_NewOrFail(&sg->rings[1], 9);
    for (int i = 0; i < 9; i++) {
        int id = 0x2580001;
        IntRing_Set(&sg->rings[1], &id, i);
    }
    int n2 = sg->entryCount;
    int k2 = 0;
    for (int i = 0; i < n2; i++) {
        int id = sg->entryImages[i];
        IntRing_Set(&sg->rings[1], &id, 8 - k2);
        k2++;
    }
}
