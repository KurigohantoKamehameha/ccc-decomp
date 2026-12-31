#ifndef GAME_EMITTER_FUNCS_H
#define GAME_EMITTER_FUNCS_H

#include "game/addr.h"

typedef struct Emitter Emitter;
typedef struct EmitterEntry EmitterEntry;
typedef struct Mat4A Mat4A;
typedef struct Particle Particle;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Emitter_ApplyDepthFade(Emitter *emitter, float depth, unsigned char *alpha);
void Emitter_BuildQuads(Emitter *emitter);
Mat4A *Emitter_BuildRotation(Emitter *emitter, void *rotation);
void Emitter_Clear(Emitter *emitter);
void Emitter_Draw(Emitter *emitter, Addr pack);
void Emitter_DrawBatch(Emitter *emitter, void *pack);
void Emitter_DrawBlur(Addr emitter, Addr pack);
void Emitter_DrawByKind(Emitter *emitter, Addr pack);
void Emitter_DrawFlares(Emitter *emitter, void *pack);
void Emitter_DrawKind4(Addr emitter, Addr pack);
void Emitter_DrawKind6(Addr emitter, Addr pack);
void Emitter_DrawKind9(Addr emitter, Addr pack);
void Emitter_DrawScreenParticles(Addr emitter, Addr pack);
float Emitter_GetMaxLife(Emitter *emitter);
void Emitter_GetSpawnBase(Emitter *emitter, Vec3 *out, Vec3 *outOrigin, Particle *particle, Vec3 *basePos);
void Emitter_GetSpawnDirection(Emitter *emitter, Vec3 *out, Mat4A *rotation, Vec3 *dir, Vec3 *pos, Vec3 *origin, float spreadAngle, float spreadRandom);
void Emitter_GetSpawnOffset(Emitter *emitter, Mat4A *out, Particle *particle, Vec3 *size, Mat4A *rotation);
int Emitter_HasParticle(Addr emitter, short node);
void Emitter_PrepareDraw(Emitter *emitter, void *pack);
void Emitter_SetBlend(Emitter *emitter);
int Emitter_Setup(Emitter *emitter, char *base, EmitterEntry *entry, short parentEmitter, unsigned char index, int flag);
void Emitter_SpawnFromParent(Emitter *emitter);
void Emitter_SpawnParticles(Emitter *emitter);
void Emitter_Update(Emitter *emitter, float dt);
void Emitter_UpdateParticles(Emitter *emitter);
void Emitter_UpdateSpawn(Emitter *emitter);
#ifdef __cplusplus
}
#endif

#endif
