#ifndef GAME_COLLISION_GROUP_FUNCS_H
#define GAME_COLLISION_GROUP_FUNCS_H

typedef struct CollisionGroup CollisionGroup;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
void *CollisionGroup_Add(int a, char *list, int c, void *mat);
void CollisionGroup_Clear(CollisionGroup *group);
void CollisionGroup_Init(CollisionGroup *group);
int CollisionGroup_RayCast(CollisionGroup *collisionGroup, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id);
int CollisionGroup_SphereCast(CollisionGroup *collisionGroup, Vec3WA *a, int m, int, Vec4A *out, Vec3WA *on, Vec3WA *id, float rad);
#ifdef __cplusplus
}
#endif

#endif
