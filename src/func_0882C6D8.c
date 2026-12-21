typedef struct __attribute__((aligned(16))) {
    float x, y, z;
} Vector;

typedef struct {
    char pad00[0x330];
    Vector center, point;
} Orbit;

extern void Vfpu_Vec3Scale(Vector *, const Vector *, float);
extern void Vfpu_Vec3Add(Vector *, const Vector *, const Vector *);

static inline void CopyXYZ(Vector *to, const Vector *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void func_0882C6D8(Orbit *orbit, const Vector *direction, float distance)
{
    Vector position, offset, point, center;
    Vector pointStep, pointSum, centerStep, centerSum;
    Vfpu_Vec3Scale(&pointStep, direction, distance);
    CopyXYZ(&offset, &pointStep);
    Vector *offsetPtr = &offset;
    Vfpu_Vec3Add(&pointSum, &orbit->point, offsetPtr);
    CopyXYZ(&position, &pointSum);
    point = position;
    Vfpu_Vec3Scale(&centerStep, direction, distance);
    CopyXYZ(&offset, &centerStep);
    Vfpu_Vec3Add(&centerSum, &orbit->center, &offset);
    CopyXYZ(&position, &centerSum);
    center = position;
    orbit->point = point;
    orbit->center = center;
}
