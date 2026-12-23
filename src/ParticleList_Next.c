#include "game/particle_list.h"

struct S { char pad[0xC8]; int fC8; };


struct S2 { char pad0[0x240]; short f240; };
struct S2 *ParticlePool_Get(int);
struct S2 *ParticleList_Next(struct ParticleListNode *p){ struct S2 *r; if (p->f4 < 0) return 0; p->current = p->previous; p->previous = p->f4; r = ParticlePool_Get(p->previous); p->f4 = r->f240; return r; }
