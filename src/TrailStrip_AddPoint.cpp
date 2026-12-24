#include "game/vec.h"
#include "game/trail_strip.h"

extern "C" void TrailStrip_AddPoint(TrailStrip *r, const Vec3W *v)
{
    r->points[r->index] = *v;
    r->index++;
    r->index &= 0x1F;
    r->count++;
    if (r->count > 32)
        r->count = 32;
}
