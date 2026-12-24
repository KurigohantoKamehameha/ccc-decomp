#include "game/vec.h"
#include "game/trail_strip.h"

extern "C" void TrailStrip_AddPoint(TrailStrip *trailStrip, const Vec3W *v)
{
    trailStrip->points[trailStrip->index] = *v;
    trailStrip->index++;
    trailStrip->index &= 0x1F;
    trailStrip->count++;
    if (trailStrip->count > 32)
        trailStrip->count = 32;
}
