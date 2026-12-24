#ifndef GAME_COLLISION_FUNCS_H
#define GAME_COLLISION_FUNCS_H

typedef struct Collision Collision;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
void Collision_Delete(Collision *collision);
void *Collision_RayCast(Collision *s, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id);
void Collision_SetEnabled(Collision *o, unsigned char on);
void *Collision_SphereCast(Collision *s, Vec3WA *a, int m, int zz, Vec4A *out, Vec3WA *on, int id, float rad);
#ifdef __cplusplus
}
#endif

#endif
