#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/effect_track_pool_funcs.h"

struct I {
    int v;

    I(int x) : v(x) {}
};

int EffectTrackPool_New(int a, int b)
{
    I hb(b);
    I ha(a);
    EffectTrack *e = EffectTrackPool_Take();
    b = hb.v;
    a = ha.v;
    if (e) {
        EffectTrack_Setup(e, a, (unsigned short *)b);
        return e->id;
    }
    return -1;
}
