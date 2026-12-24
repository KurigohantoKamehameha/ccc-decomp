#include "game/int_ring.h"
#include "game/int_ring_funcs.h"
struct S3;
struct S2;

struct S3 {
    int items[1];
};

struct S2 {
    int value;
};

int IntRing_Set(IntRing *intRing, int *p1, int p2)
{
    if (((S3 *)intRing->data) == 0) {
        return 0;
    }
    if (((unsigned int)p2 < (unsigned int)intRing->size) == 0) {
        return 0;
    }
    ((S3 *)intRing->data)->items[p2] = ((S2 *)p1)->value;
    return 0x1;
}
