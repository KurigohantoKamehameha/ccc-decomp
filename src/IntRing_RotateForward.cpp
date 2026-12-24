#include "game/int_ring.h"
extern "C" int abs(int);

extern "C" void IntRing_RotateForward(IntRing *a0)
{
    if (!a0->data) {
        return;
    }
    int first = a0->data[0];
    for (unsigned int i = 0; i < ((unsigned int)a0->size) - 1; i++) {
        int *p = &a0->data[i];
        p[0] = p[1];
    }
    a0->data[((unsigned int)a0->size) - 1] = first;
    a0->index++;
    if (a0->index < 0) {
        int r = abs(a0->index) % ((unsigned int)a0->size);
        a0->index = -r;
    } else {
        a0->index = a0->index % ((unsigned int)a0->size);
    }
}
