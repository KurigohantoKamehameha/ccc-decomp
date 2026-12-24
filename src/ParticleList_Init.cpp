#include "game/particle_list.h"

extern "C" void ParticleList_Init(ParticleList *p0)
{
    p0->first = -1;
    p0->next = -1;
    p0->count = 0;
}
