#include "game/vec.h"
#include "game/actor.h"
extern "C" {
typedef struct Save { char p[8]; int f8; int fC; char p10[0x24 - 0x10]; int f24; int f28; char p2C[0x88 - 0x2C]; char family[0xC]; char given[0xC]; char nick[0xC]; char pAC[0xEB0 - 0xAC]; char servant[4]; } Save;
typedef struct G2 { int a; unsigned int f; int f8; int fC; } G2;
extern char D_089A7AE8[1], D_089A7AF0[1], D_089A7AF8[1];
extern void func_0880970C(void *);


void Actor_SetPos(Actor *b, float x, float y, float z)
{
    Vec3 *v;
    b->pos.x = x;
    b->pos.y = y;
    b->pos.z = z;
    b->target.x = x;
    b->target.y = y;
    b->target.z = z;
    v = &b->target;
    if (v) {
        b->startPos.x = v->x;
        b->startPos.y = v->y;
        b->startPos.z = v->z;
    }
    func_0880970C(b);
}

}
