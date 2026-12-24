#ifndef GAME_EMITTER_FUNCS_H
#define GAME_EMITTER_FUNCS_H

typedef struct Emitter Emitter;
typedef struct EmitterEntry EmitterEntry;
typedef struct Mat4A Mat4A;
typedef struct Particle Particle;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Emitter_ApplyDepthFade(Emitter *o, float t, unsigned char *a);
void Emitter_BuildQuads(Emitter *o);
Mat4A *Emitter_BuildRotation(Emitter *emitter, void *r);
void Emitter_Clear(Emitter *emitter);
void Emitter_Draw(Emitter *o, int x);
void Emitter_DrawBatch(Emitter *b, void *dst);
void Emitter_DrawBlur(int p0, int p1);
void Emitter_DrawByKind(Emitter *emitter, int a);
void Emitter_DrawFlares(Emitter *s0, void *s1);
void Emitter_DrawKind4(int p0, int p1);
void Emitter_DrawKind6(int p0, int p1);
void Emitter_DrawKind9(int a, int b);
void Emitter_DrawScreenParticles(int arg0, int arg1);
float Emitter_GetMaxLife(Emitter *o);
void Emitter_GetSpawnBase(Emitter *o, Vec3 *out, Vec3 *d, Particle *q, Vec3 *src);
void Emitter_GetSpawnDirection(Emitter *o, Vec3 *out, Mat4A *m, Vec3 *v, Vec3 *a, Vec3 *b, float ang, float rnd);
void Emitter_GetSpawnOffset(Emitter *n, Mat4A *out, Particle *particle, Vec3 *val, Mat4A *m);
int Emitter_HasParticle(int arg0, short arg1);
void Emitter_PrepareDraw(Emitter *a0, void *a1);
void Emitter_SetBlend(Emitter *a);
int Emitter_Setup(Emitter *o, char *base, EmitterEntry *r, short id, unsigned char c, int fl);
void Emitter_SpawnFromParent(Emitter *o);
void Emitter_SpawnParticles(Emitter *o);
void Emitter_Update(Emitter *o, float dt);
void Emitter_UpdateParticles(Emitter *emitter);
void Emitter_UpdateSpawn(Emitter *o);
#ifdef __cplusplus
}
#endif

#endif
