#include "game/int_ring.h"
extern "C" int abs(int);

extern "C" void IntRing_RotateBack(IntRing *a0)
{
    if (!a0->data) {
        return;
    }
    int n = ((unsigned int)a0->size) - 1;
    int last = a0->data[n];
    for (int i = n; i > 0; i--) {
        a0->data[i] = a0->data[i - 1];
    }
    a0->data[0] = last;
    a0->index--;
    if (a0->index < 0) {
        int r = abs(a0->index) % ((unsigned int)a0->size);
        a0->index = -r;
    } else {
        a0->index = a0->index % ((unsigned int)a0->size);
    }
}
