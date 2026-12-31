#ifndef GAME_COLLISION_DATA_FUNCS_H
#define GAME_COLLISION_DATA_FUNCS_H

#include "game/addr.h"

typedef struct CollisionMesh CollisionMesh;
typedef struct CollisionTriangle CollisionTriangle;
typedef struct DesignData DesignData;
typedef struct Mat4 Mat4;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
void CollisionData_DeleteSeenFlags(void *flags);
void CollisionData_Free(void *data);
CollisionMesh *CollisionData_Load(const void *name, int mode);
void *CollisionData_NewSeenFlags(DesignData *designData);
CollisionTriangle *CollisionData_RayCast(CollisionMesh *collisionMesh, Vec3WA *a, Vec3WA *b, int mask, Addr useGrid, Vec4A *out, Vec3WA *outNormal, int *attr, Mat4 *matrix);
CollisionTriangle *CollisionData_SphereCast(CollisionMesh *collisionMesh, Vec3WA *a, int mask, Addr useGrid, Vec4A *out, Vec3WA *outNormal, int *count, Mat4 *matrix, float radius);
#ifdef __cplusplus
}
#endif

#endif
