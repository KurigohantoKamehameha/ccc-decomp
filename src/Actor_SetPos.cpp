#include "game/vec.h"
#include "game/actor.h"
extern "C" {
typedef struct Save { char p[8]; int f8; int fC; char p10[0x24 - 0x10]; int f24; int f28; char p2C[0x88 - 0x2C]; char family[0xC]; char given[0xC]; char nick[0xC]; char pAC[0xEB0 - 0xAC]; char servant[4]; } Save;
typedef struct G2 { int a; unsigned int f; int f8; int fC; } G2;
extern char g_DefaultFamilyName[1], g_DefaultGivenName[1], D_089A7AF8[1];
extern void Actor_UpdateWorldMatrix(void *);


void Actor_SetPos(Actor *actor, float x, float y, float z)
{
    Vec3WA *v;
    actor->pos.x = x;
    actor->pos.y = y;
    actor->pos.z = z;
    actor->position.x = x;
    actor->position.y = y;
    actor->position.z = z;
    v = &actor->position;
    if (v) {
        actor->resource.position.x = v->x;
        actor->resource.position.y = v->y;
        actor->resource.position.z = v->z;
    }
    Actor_UpdateWorldMatrix(actor);
}

}
