#ifndef GAME_PARTICLE_FUNCS_H
#define GAME_PARTICLE_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Emitter Emitter;
typedef struct Mat4 Mat4;
typedef struct Mat44A Mat44A;
typedef struct Model Model;
typedef struct Particle Particle;
typedef struct ParticleMtx4 ParticleMtx4;
typedef struct ParticleNode ParticleNode;
typedef struct ParticleSpawn ParticleSpawn;
typedef struct ParticleView ParticleView;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Particle_AddLight(Particle *particle, Emitter *emitter);
void Particle_BuildFlare(void *o, Emitter *emitter);
float Particle_BuildMatrix(Particle *particle, Mat44A *out, int arg2);
void Particle_BuildMatrixTrap(void);
void Particle_BuildQuad(Particle *particle, Emitter *emitter, unsigned int vertexIndex);
unsigned char Particle_CheckVisible(Particle *particle, Emitter *emitter, float *outDepth);
unsigned char Particle_CheckVisibleBillboard(Particle *particle, Emitter *emitter, ParticleMtx4 *matrix, float *outDepth);
unsigned char Particle_CheckVisibleModel(Particle *particle, Emitter *emitter, Mat4 *matrix);
unsigned char Particle_CheckVisibleScreen(Particle *particle, Emitter *emitter, ParticleView *matrix);
void Particle_CheckVisibleStub(Particle *particle, unsigned char *arg1, float arg2, float arg3, float arg4);
unsigned char Particle_CheckVisiblePoint(Particle *particle, Emitter *emitter, ParticleNode *matrix, float *outDepth);
void Particle_Clear(Particle *particle);
void Particle_Draw(Particle *particle, Emitter *emitter, Addr pack);
void Particle_DrawBlur(Particle *particle, Emitter *emitter, Addr arg2);
void Particle_DrawBurst(Particle *particle, Emitter *emitter, Addr arg2);
void Particle_DrawKind6(Particle *o, Emitter *emitter, Addr arg2);
void Particle_DrawKind9(Particle *particle, Emitter *emitter, Addr arg2);
void Particle_DrawModel(Particle *particle, Emitter *emitter, Addr arg2);
void Particle_DrawPoint(Particle *particle, Addr emitter, Addr pack);
void Particle_DrawPointShape(Addr particle, int mode, unsigned short node);
void Particle_DrawQuad(Particle *particle, Emitter *emitter, void *pack);
void Particle_DrawScreen(void *particle, Emitter *emitter, Addr pack);
void Particle_DrawShape(Particle *particle, int mode, int node, void *matrix);
void Particle_DrawTrail(Particle *particle, Emitter *emitter, void *pack);
void Particle_GetAttachPos(Particle *particle, Vec3 *out, Emitter *emitter, Addr unused, int usePrevious);
unsigned char Particle_GetDepth(Addr particle, Emitter *emitter, int *matrix, float *depth);
void Particle_GetForceLocal(Particle *particle, Vec3 *out, float scale);
void Particle_GetForceRotated(Particle *particle, Vec3 *out, float scale);
void Particle_GetForceWorld(Addr particle, Vec3 *out, float scale);
void Particle_GetWorldPos(Particle *particle, Vec3 *out);
void Particle_InitBurst(Particle *particle, void *arg1);
void Particle_InitModel(Particle *particle, void *arg1);
int Particle_InitModelStub(Addr arg0, int arg1);
void Particle_InitTrail(Addr particle, void *arg1);
void Particle_MarkTrailDirty(Particle *particle, Emitter *emitter);
void Particle_PrepareDraw(Particle *particle);
void Particle_Update(void *particle, Emitter *emitter);
void Particle_UpdateBlur(void *o, Emitter *emitter);
void Particle_UpdateBlurStub(Addr arg0);
void Particle_UpdateModelSpeed(Particle *particle, Emitter *emitter);
void Particle_UpdateMove(void *particle, Emitter *emitter);
void Particle_UpdateRotation(Particle *particle, int mode, int arg2);
void Particle_UpdateSpin(Particle *particle, Emitter *emitter);
#ifdef __cplusplus
bool Particle_Setup(Particle *particle, ParticleSpawn *particleSpawn);
}
#endif

#endif
