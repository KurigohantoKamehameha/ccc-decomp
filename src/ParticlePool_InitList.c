#include "game/particle.h"

struct G { struct Particle *arr; int n; int f8; int fC; };
extern struct G g_ParticlePool;
void Particle_Clear(struct Particle *);
char *ParticlePool_InitList(char *base, int n){ int i; char *end; base = (char *)(((int)base + 0x1F) & ~0x1F); end = base + n * 0x250; g_ParticlePool.arr = (struct Particle *)base; g_ParticlePool.n = n; g_ParticlePool.f8 = 0; g_ParticlePool.fC = 0; for (i = 0; i < n; i++) Particle_Clear(&g_ParticlePool.arr[i]); return end; }
