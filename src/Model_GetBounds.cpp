#include "game/vec.h"
#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
void Model_GetBounds(Model *o, Vec4 *hi, Vec4 *lo)
{
    Vec4 b, a;
    a.x = ((ModelData *)o->data)->boundsMin.x * o->scale;
    a.y = ((ModelData *)o->data)->boundsMin.y * o->scale;
    a.z = ((ModelData *)o->data)->boundsMin.z * o->scale;
    b.x = ((ModelData *)o->data)->boundsMax.x * o->scale;
    b.y = ((ModelData *)o->data)->boundsMax.y * o->scale;
    b.z = ((ModelData *)o->data)->boundsMax.z * o->scale;
    if (hi) {
        hi->x = b.x;
        hi->y = b.y;
        hi->z = b.z;
    }
    if (lo) {
        lo->x = a.x;
        lo->y = a.y;
        lo->z = a.z;
    }
}
}
