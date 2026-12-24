#include "game/particle_list.h"
#include "game/particle_list_funcs.h"

void ParticleList_Init(ParticleList *particleList)
{
    particleList->first = -1;
    particleList->next = -1;
    particleList->count = 0;
}
