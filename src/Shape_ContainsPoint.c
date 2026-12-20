#include "game/funcs.h"
#include "game/protos.h"
typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vector;

typedef struct __attribute__((aligned(16))) {
    float x, y, z;
} Bound;

typedef struct {
    Vector rows[4];
} Matrix;

typedef struct {
    char pad00[0x14];
    float angle;
    char pad18[12];
    float radius;
    int pad28;
    unsigned flags;
    Bound minimum, maximum;
} Shape;

extern int func_088F420C(const Vector *, const Vector *, float, float);
extern void sceVfpuMatrix4RotY(Matrix *, const Matrix *, float);
extern void func_08998CAC(Matrix *, const Matrix *, const Vector *);
extern int func_088F3CD8(const Vector *, const Bound *, const Bound *, const Matrix *);

int Shape_ContainsPoint(const Vector *origin, const Shape *shape, const Vector *point)
{
    if (shape->flags & 8) {
        if (!func_088F420C(point, origin, 0.0f, shape->radius)) return 0;
    } else if (shape->flags & 16) {
        Matrix transform;
        Vector position;
        Bound minimum;
        Vfpu_Mat4Identity(&transform);
        sceVfpuMatrix4RotY(&transform, &transform, shape->angle);
        position.x = origin->x;
        position.y = origin->y;
        position.z = origin->z;
        position.w = 1.0f;
        minimum = shape->minimum;
        if (minimum.y == 0.0f) minimum.y = -0.1f;
        func_08998CAC(&transform, &transform, &position);
        if (!func_088F3CD8(point, &minimum, &shape->maximum, &transform)) return 0;
    }
    return 1;
}
