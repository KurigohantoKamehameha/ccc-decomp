#include "game/vec.h"
#include "game/effect.h"
extern "C" {

typedef struct Ent28 {
    Vec3 v0;
    Vec3 v1;
    float f18;
} Ent28;
typedef struct SubD8 {
    char pad0[0xC];
    Ent28 arr[8];
    unsigned char count;
} SubD8;

void Effect_AddLight(Effect *o, Vec3 *a, Vec3 *b, float f) {
    if (((SubD8 *)o->camera)->count < 8) {
        Ent28 *e = &((SubD8 *)o->camera)->arr[((SubD8 *)o->camera)->count];
        e->v0 = *a;
        e->v1 = *b;
        e->f18 = f;
        ((SubD8 *)o->camera)->count++;
    }
}

}
