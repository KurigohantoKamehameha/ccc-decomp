#ifndef GAME_COLLISION_DATA_FUNCS_H
#define GAME_COLLISION_DATA_FUNCS_H

typedef struct CollisionMesh CollisionMesh;
typedef struct CollisionTriangle CollisionTriangle;
typedef struct DesignData DesignData;
typedef struct Mat4 Mat4;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
void CollisionData_DeleteSeenFlags(void *p);
void CollisionData_Free(void *p);
CollisionMesh *CollisionData_Load(const void *name, int mode);
void *CollisionData_NewSeenFlags(DesignData *designData);
CollisionTriangle *CollisionData_RayCast(CollisionMesh *collisionMesh, Vec3WA *a, Vec3WA *b, int mask, int grid, Vec4A *out, Vec3WA *on, int *attr, Mat4 *xf);
CollisionTriangle *CollisionData_SphereCast(CollisionMesh *collisionMesh, Vec3WA *a, int mask, int grid, Vec4A *out, Vec3WA *on, int *count, Mat4 *xf, float rad);
#ifdef __cplusplus
}
#endif

#endif
