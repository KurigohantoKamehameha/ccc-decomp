#include "game/vec.h"
#include "game/model.h"
struct Sub { char pad[0x38]; struct Vec3 pos; float w; };

void Model_GetBoundSphere(struct Model *o, struct Vec3 *outPos, float *outW) {
    struct Vec3 pos;
    float w;
    pos.x = ((struct Sub *)o->data)->pos.x;
    pos.y = ((struct Sub *)o->data)->pos.y;
    pos.z = ((struct Sub *)o->data)->pos.z;
    w = ((struct Sub *)o->data)->w;
    if (outPos) {
        outPos->x = pos.x;
        outPos->y = pos.y;
        outPos->z = pos.z;
    }
    if (!outW) return;
    *outW = w;
}
