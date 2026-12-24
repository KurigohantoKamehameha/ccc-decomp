#include "game/vec.h"
#include "game/actor.h"

extern "C" {
struct Obj { char p[0xDC]; void (*fn)(void); int fE0; void *owner; };
Obj *EffectSystem_Create(int, int);
void Model_GetWorldMatrixById(void *, int, Mat44 *);
void Vfpu_Mat4Identity(Mat44 *);
void Effect_SetMatrix(Obj *, Mat44 *);
void FieldEffect_FollowActor(void);
void Actor_SpawnReappearEffect(Actor *actor)
{
    Obj *o = EffectSystem_Create(0x22C5000, 1);
    if (o) {
        Mat44 a, b;
        Model_GetWorldMatrixById( (char *)&actor->resource, 0, &b);
        Vfpu_Mat4Identity(&a);
        a.m[3][0] -= b.m[3][0];
        a.m[3][1] -= b.m[3][1];
        a.m[3][2] -= b.m[3][2];
        Effect_SetMatrix(o, &a);
        o->fn = FieldEffect_FollowActor;
        o->owner = actor;
    }
}
}
