#include "game/particle_list.h"

struct S2;

struct S2 { char pad0[0x240]; short f240; };
extern "C" S2* ParticlePool_Get(int);
extern "C" void* ParticleList_First(ParticleListNode* p0){ if (p0->f6 < 0) { return 0; } S2* r0 = ParticlePool_Get(p0->f6); p0->current = -1; p0->previous = p0->f6; p0->f4 = r0->f240; return r0; }
