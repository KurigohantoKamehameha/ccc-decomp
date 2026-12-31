#ifndef GAME_PARTICLE_POOL_GLOBALS_H
#define GAME_PARTICLE_POOL_GLOBALS_H

#include "game/ref.h"
#include "game/particle.h"

#ifdef __cplusplus
extern "C" {
#endif
extern ParticlePool g_ParticlePool;
extern REF(struct ParticleNode) g_ParticleNodes;
#ifdef __cplusplus
}
#endif

#endif
