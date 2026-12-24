#include "game/int_ring.h"
struct S3;
struct S2;

struct S3 {
    int items[1];
};

struct S2 {
    int value;
};

extern "C" int IntRing_Set(IntRing *p0, S2 *p1, int p2)
{
    if (((S3 *)p0->data) == 0) {
        return 0;
    }
    if (((unsigned int)p2 < (unsigned int)p0->size) == 0) {
        return 0;
    }
    ((S3 *)p0->data)->items[p2] = p1->value;
    return 0x1;
}
