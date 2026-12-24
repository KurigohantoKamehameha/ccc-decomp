#include "game/vec.h"
#include "game/actor.h"
extern "C" {
typedef struct Save { char p[8]; int f8; int fC; char p10[0x24 - 0x10]; int f24; int f28; char p2C[0x88 - 0x2C]; char family[0xC]; char given[0xC]; char nick[0xC]; char pAC[0xEB0 - 0xAC]; char servant[4]; } Save;
typedef struct G2 { int a; unsigned int f; int f8; int fC; } G2;
extern char g_DefaultFamilyName[1], g_DefaultGivenName[1], D_089A7AF8[1];
extern void Actor_UpdateWorldMatrix(void *);


void Actor_SetPos(Actor *b, float x, float y, float z)
{
    Vec3WA *v;
    b->pos.x = x;
    b->pos.y = y;
    b->pos.z = z;
    b->position.x = x;
    b->position.y = y;
    b->position.z = z;
    v = &b->position;
    if (v) {
        b->resource.position.x = v->x;
        b->resource.position.y = v->y;
        b->resource.position.z = v->z;
    }
    Actor_UpdateWorldMatrix(b);
}

}
