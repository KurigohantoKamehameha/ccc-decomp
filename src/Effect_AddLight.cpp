#include "game/vec.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
extern "C" {
typedef struct Ent28 {
    Vec3 position;
    Vec3 color;
    float radiusSquared;
} Ent28;

typedef struct SubD8 {
    char pad0[0xC];
    Ent28 lights[8];
    unsigned char count;
} SubD8;

void Effect_AddLight(Effect *o, Vec3 *a, Vec3 *b, float f)
{
    if (((SubD8 *)o->lights)->count < 8) {
        Ent28 *e = &((SubD8 *)o->lights)->lights[((SubD8 *)o->lights)->count];
        e->position = *a;
        e->color = *b;
        e->radiusSquared = f;
        ((SubD8 *)o->lights)->count++;
    }
}
}
