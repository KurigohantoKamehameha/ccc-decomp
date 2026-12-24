#include "game/particle.h"

struct ParticleView : Particle {
    short Get() { return next; }

    void Set(short v) { next = v; }
};

extern "C" {

struct S {
    short current;
    short previous;
    short nextIndex;
    short first;
    short next;
    unsigned short count;
};

void ParticleList_RemoveCurrentStub(int);
ParticleView *ParticlePool_Get(int);
void ParticlePool_Free(int);

void ParticleList_RemoveCurrent(S *s)
{
    if (s == 0)
        return;
    ParticleList_RemoveCurrentStub(s->previous);
    if (s->previous == s->next)
        s->next = s->current;
    if (s->current >= 0) {
        ParticleView *a = ParticlePool_Get(s->current);
        ParticleView *b = ParticlePool_Get(s->previous);
        a->Set(b->Get());
        s->nextIndex = b->next;
        ParticlePool_Free(s->previous);
        s->previous = s->current;
    } else {
        ParticleView *b = ParticlePool_Get(s->previous);
        s->first = s->nextIndex = b->next;
        ParticlePool_Free(s->previous);
        s->previous = -1;
    }
    if (s->count > 0)
        s->count--;
}
}
