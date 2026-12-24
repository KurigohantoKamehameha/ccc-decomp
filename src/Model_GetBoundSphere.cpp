#include "game/vec.h"
#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
void Model_GetBoundSphere(Model *o, Vec3 *outPos, float *outW)
{
    struct Vec3 pos;
    float w;
    pos.x = ((struct ModelData *)o->data)->center.x;
    pos.y = ((struct ModelData *)o->data)->center.y;
    pos.z = ((struct ModelData *)o->data)->center.z;
    w = ((struct ModelData *)o->data)->radius;
    if (outPos) {
        outPos->x = pos.x;
        outPos->y = pos.y;
        outPos->z = pos.z;
    }
    if (!outW)
        return;
    *outW = w;
}
}
