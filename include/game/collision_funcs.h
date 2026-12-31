#ifndef GAME_COLLISION_FUNCS_H
#define GAME_COLLISION_FUNCS_H

#include "game/addr.h"

typedef struct Collision Collision;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
void Collision_Delete(Collision *collision);
void *Collision_RayCast(Collision *collision, Vec3WA *a, Vec3WA *b, int mask, Vec4A *out, Vec3WA *outNormal, Addr attr);
void Collision_SetEnabled(Collision *collision, unsigned char on);
void *Collision_SphereCast(Collision *collision, Vec3WA *a, int mask, int zz, Vec4A *out, Vec3WA *outNormal, Addr count, float radius);
#ifdef __cplusplus
}
#endif

#endif
