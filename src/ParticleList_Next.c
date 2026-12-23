struct S { char pad[0xC8]; int fC8; };

struct S1 { short f0; short f2; short f4; };
struct S2 { char pad0[0x240]; short f240; };
struct S2 *ParticlePool_Get(int);
struct S2 *ParticleList_Next(struct S1 *p){ struct S2 *r; if (p->f4 < 0) return 0; p->f0 = p->f2; p->f2 = p->f4; r = ParticlePool_Get(p->f2); p->f4 = r->f240; return r; }
