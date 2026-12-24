#include "game/effect_track.h"

struct I {
    int v;

    I(int x) : v(x) {}
};

extern "C" EffectTrack *EffectTrackPool_Take(void);
extern "C" void EffectTrack_Setup(EffectTrack *, int, int);

extern "C" int EffectTrackPool_New(int a, int b)
{
    I hb(b);
    I ha(a);
    EffectTrack *e = EffectTrackPool_Take();
    b = hb.v;
    a = ha.v;
    if (e) {
        EffectTrack_Setup(e, a, b);
        return e->id;
    }
    return -1;
}
