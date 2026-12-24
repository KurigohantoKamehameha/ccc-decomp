#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {
typedef struct Matrix
{
    Vec4A rows[4];
} Matrix;

typedef struct Shape
{
    char pad00[0x14];
    float angle;
    char pad18[12];
    float radius;
    int pad28;
    unsigned flags;
    Vec3A minimum, maximum;
} Shape;

extern int Sphere_Overlaps(const Vec4A *, const Vec4A *, float, float);
extern void sceVfpuMatrix4RotY(Matrix *, const Matrix *, float);
extern void Vfpu_Mat4Translate(Matrix *, const Matrix *, const Vec4A *);
extern int Box_ContainsPoint(const Vec4A *, const Vec3A *, const Vec3A *, const Matrix *);

int Shape_ContainsPoint(const Vec4A *origin, const Shape *shape, const Vec4A *point)
{
    if (shape->flags & 8) {
        if (!Sphere_Overlaps(point, origin, 0.0f, shape->radius))
            return 0;
    } else if (shape->flags & 16) {
        Matrix transform;
        Vec4A position;
        Vec3A minimum;
        Vfpu_Mat4Identity(&transform);
        sceVfpuMatrix4RotY(&transform, &transform, shape->angle);
        position.x = origin->x;
        position.y = origin->y;
        position.z = origin->z;
        position.w = 1.0f;
        minimum = shape->minimum;
        if (minimum.y == 0.0f)
            minimum.y = -0.1f;
        Vfpu_Mat4Translate(&transform, &transform, &position);
        if (!Box_ContainsPoint(point, &minimum, &shape->maximum, &transform))
            return 0;
    }
    return 1;
}
}
