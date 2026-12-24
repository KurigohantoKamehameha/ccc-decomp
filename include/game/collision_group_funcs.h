#ifndef GAME_COLLISION_GROUP_FUNCS_H
#define GAME_COLLISION_GROUP_FUNCS_H

struct CollisionGroup;
struct Vec3WA;
struct Vec4A;

extern "C" {
void *CollisionGroup_Add(int a, char *list, int c, void *mat);
void CollisionGroup_Clear(CollisionGroup *group);
void CollisionGroup_Init(CollisionGroup *group);
int CollisionGroup_RayCast(CollisionGroup *collisionGroup, Vec3WA *a, Vec3WA *b, int m, Vec4A *out, Vec3WA *on, int id);
int CollisionGroup_SphereCast(CollisionGroup *collisionGroup, Vec3WA *a, int m, int, Vec4A *out, Vec3WA *on, Vec3WA *id, float rad);
}

#endif
