#include "game/vec.h"

struct Sub { char pad[0x38]; struct Vec3 pos; float w; };
struct Obj { int f00; struct Sub *sub; };
void Model_GetBoundSphere(struct Obj *o, struct Vec3 *outPos, float *outW) {
    struct Vec3 pos;
    float w;
    pos.x = o->sub->pos.x;
    pos.y = o->sub->pos.y;
    pos.z = o->sub->pos.z;
    w = o->sub->w;
    if (outPos) {
        outPos->x = pos.x;
        outPos->y = pos.y;
        outPos->z = pos.z;
    }
    if (!outW) return;
    *outW = w;
}
