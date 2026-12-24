#include "game/vec.h"

extern "C" {

typedef struct RandBox {
    float radius;
    float height;
} RandBox;

void Random_VecInBox(Vec3 *, Vec3 *);
float Vec3_LengthSq(Vec3 *);
float Random_Float01(void);

void Random_VecInSphere(Vec3 *out, float *in)
{
    float r = ((RandBox *)in)->radius;
    float d = r * 2.0f;
    Vec3 box;
    float r2;
    box.z = d;
    box.y = d;
    box.x = d;
    r2 = r * r;
    do {
        Random_VecInBox(out, &box);
    } while (Vec3_LengthSq(out) > r2);
    out->y = Random_Float01() * ((RandBox *)in)->height;
}
}
