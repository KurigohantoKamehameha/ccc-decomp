#include "game/particle.h"

struct G { struct Particle *arr; int n; int f8; int fC; };
extern struct G D_08AF08E8;
void Particle_Clear(struct Particle *);
char *ParticlePool_InitList(char *base, int n){ int i; char *end; base = (char *)(((int)base + 0x1F) & ~0x1F); end = base + n * 0x250; D_08AF08E8.arr = (struct Particle *)base; D_08AF08E8.n = n; D_08AF08E8.f8 = 0; D_08AF08E8.fC = 0; for (i = 0; i < n; i++) Particle_Clear(&D_08AF08E8.arr[i]); return end; }
