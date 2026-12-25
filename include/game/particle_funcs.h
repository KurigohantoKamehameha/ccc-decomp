#ifndef GAME_PARTICLE_FUNCS_H
#define GAME_PARTICLE_FUNCS_H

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
void Particle_AddLight(Particle *o, Emitter *emitter);
void Particle_BuildFlare(void *o, Emitter *emitter);
float Particle_BuildMatrix(Particle *o, Mat44A *out, int arg2);
void Particle_BuildMatrixTrap(void);
void Particle_BuildQuad(Particle *s, Emitter *emitter, unsigned int idx);
unsigned char Particle_CheckVisible(Particle *particle, Emitter *emitter, float *outDepth);
unsigned char Particle_CheckVisibleBillboard(Particle *a0, Emitter *a1, ParticleMtx4 *a2, float *a3);
unsigned char Particle_CheckVisibleModel(Particle *o, Emitter *e, Mat4 *m);
unsigned char Particle_CheckVisibleScreen(Particle *a, Emitter *b, ParticleView *o);
void Particle_CheckVisibleStub(Particle *particle, unsigned char *arg1, float arg2, float arg3, float arg4);
unsigned char Particle_CheckVisibleTrail(Particle *particle, Emitter *emitter, ParticleNode *matrix, float *outDepth);
void Particle_Clear(Particle *particle);
void Particle_Draw(Particle *o, Emitter *x, int a);
void Particle_DrawBlur(Particle *a, Emitter *b, int arg2);
void Particle_DrawBurst(Particle *e, Emitter *o, int arg2);
void Particle_DrawKind6(Particle *o, Emitter *emitter, int arg2);
void Particle_DrawKind9(Particle *o, Emitter *emitter, int arg2);
void Particle_DrawModel(Particle *p0, Emitter *emitter, int arg2);
void Particle_DrawPoint(Particle *p0, int p1, int p2);
void Particle_DrawPointShape(int a, int k, unsigned short id);
void Particle_DrawQuad(Particle *p0, Emitter *p1, void *p2);
void Particle_DrawScreen(void *o, Emitter *x, int a);
void Particle_DrawShape(Particle *particle, int mode, int b, void *s);
void Particle_DrawTrail(Particle *s, Emitter *c, void *dst);
void Particle_GetAttachPos(Particle *o, Vec3 *out, Emitter *emitter, int unused, Model *m);
unsigned char Particle_GetDepth(int a, Emitter *emitter, int *oArg, float *depth);
void Particle_GetForceLocal(Particle *o, Vec3 *out, float s);
void Particle_GetForceRotated(Particle *o, Vec3 *out, float s);
void Particle_GetForceWorld(int p0, Vec3 *p1, float arg2);
void Particle_GetWorldPos(Particle *o, Vec3 *out);
void Particle_InitBurst(Particle *o, void *arg1);
void Particle_InitModel(Particle *o, void *arg1);
int Particle_InitModelStub(int arg0, int arg1);
void Particle_InitTrail(int param_1, void *arg1);
void Particle_MarkTrailDirty(Particle *s, Emitter *emitter);
void Particle_PrepareDraw(Particle *particle);
void Particle_Update(void *q, Emitter *o);
void Particle_UpdateBlur(void *o, Emitter *emitter);
void Particle_UpdateBlurStub(int arg0);
void Particle_UpdateModelSpeed(Particle *o, Emitter *emitter);
void Particle_UpdateMove(void *o, Emitter *p);
void Particle_UpdateRotation(Particle *o, int mode, int arg2);
void Particle_UpdateSpin(Particle *rotation, Emitter *emitter);
#ifdef __cplusplus
bool Particle_Setup(Particle *particle, ParticleSpawn *particleSpawn);
}
#endif

#endif
