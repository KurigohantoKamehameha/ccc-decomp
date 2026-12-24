#include "game/particle_list.h"

extern "C" void ParticleList_Init(ParticleList *particleList)
{
    particleList->first = -1;
    particleList->next = -1;
    particleList->count = 0;
}
