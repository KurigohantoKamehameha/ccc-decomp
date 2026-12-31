#ifndef GAME_COLLISION_GROUP_FUNCS_H
#define GAME_COLLISION_GROUP_FUNCS_H

#include "game/addr.h"

typedef struct CollisionGroup CollisionGroup;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
void *CollisionGroup_Add(Addr data, char *list, Addr useGrid, void *matrix);
void CollisionGroup_Clear(CollisionGroup *group);
void CollisionGroup_Init(CollisionGroup *group);
Addr CollisionGroup_RayCast(CollisionGroup *collisionGroup, Vec3WA *a, Vec3WA *b, int mask, Vec4A *out, Vec3WA *outNormal, Addr attr);
Addr CollisionGroup_SphereCast(CollisionGroup *collisionGroup, Vec3WA *a, float radius, int mask, int, Vec4A *out, Vec3WA *outNormal, Vec3WA *count);
#ifdef __cplusplus
}
#endif

#endif
