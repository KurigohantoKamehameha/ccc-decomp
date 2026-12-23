struct __attribute__((aligned(16))) OrbitVector {
    float x, y, z;
    OrbitVector() {}
    OrbitVector(const OrbitVector &v) : x(v.x), y(v.y), z(v.z) {}
};

struct Orbit {
    char pad00[0x330];
    OrbitVector center;
    OrbitVector point;
};

extern "C" void Vfpu_Vec3Sub(OrbitVector *, const OrbitVector *, const OrbitVector *);
extern "C" void Vfpu_Vec3Add(OrbitVector *, const OrbitVector *, const OrbitVector *);

extern "C" void Vec3_RotateX(OrbitVector *, const OrbitVector *, float);

extern "C" void GameCamera_OrbitX(Orbit *orbit, float angle)
{
    Orbit *orbitValue = orbit;
    OrbitVector offset, center, rotated;
    OrbitVector *out = &rotated;
    OrbitVector delta, point, sum;
    Vfpu_Vec3Sub(&delta, &orbitValue->point, &orbitValue->center);
    offset.x = delta.x;
    OrbitVector *result = &sum;
    offset.y = delta.y;
    offset.z = delta.z;
    Vec3_RotateX(out, &offset, angle);
    center.x = orbitValue->center.x;
    center.y = orbitValue->center.y;
    center.z = orbitValue->center.z;
    Vfpu_Vec3Add(result, out, (&center));
    point.x = sum.x;
    point.y = sum.y;
    point.z = sum.z;
    rotated = point;
    orbitValue->point = rotated;
}
