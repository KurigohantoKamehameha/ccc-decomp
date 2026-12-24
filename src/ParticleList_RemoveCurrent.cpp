#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"

struct ParticleView : Particle {
    short Get() { return next; }

    void Set(short v) { next = v; }
};

extern "C" {
struct ParticleListView {
    short current;
    short previous;
    short nextIndex;
    short first;
    short next;
    unsigned short count;
};

void ParticleList_RemoveCurrent(ParticleListView *s)
{
    if (s == 0)
        return;
    ParticleList_RemoveCurrentStub(s->previous);
    if (s->previous == s->next)
        s->next = s->current;
    if (s->current >= 0) {
        ParticleView *a = (ParticleView *)ParticlePool_Get(s->current);
        ParticleView *b = (ParticleView *)ParticlePool_Get(s->previous);
        a->Set(b->Get());
        s->nextIndex = b->next;
        ParticlePool_Free(s->previous);
        s->previous = s->current;
    } else {
        ParticleView *b = (ParticleView *)ParticlePool_Get(s->previous);
        s->first = s->nextIndex = b->next;
        ParticlePool_Free(s->previous);
        s->previous = -1;
    }
    if (s->count > 0)
        s->count--;
}
}
