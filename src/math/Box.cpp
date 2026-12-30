#include "game/box_funcs.h"
#include "game/libc_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

#ifdef CCC_PORT
extern "C" Mat4 Mat4_Inverse(Mat4 *);

// On the PSP a returned struct is an output pointer. Other machines pass the two in different ways.
inline void Mat4_Inverse(Mat4 *out, const void *in)
{
    *out = Mat4_Inverse((Mat4 *)in);
}
#else
extern "C" {
void Mat4_Inverse(Mat4 *, void *);
}
#endif

struct __attribute__((aligned(16))) Mtx4 {
    int m[16];
};

int Box_ContainsPoint(Vec3 *point, Vec3 *low, Vec3 *high, const Mat44A *matrix)
{
    struct Mtx4 toBox;
    struct Vec3 local;
    struct Mtx4 inverse;
    struct Vec4A moved;
    struct Vec4A world;
    Mat4_Inverse((Mat4 *)&inverse, (void *)matrix);
    toBox = inverse;
    world.x = point->x;
    world.y = point->y;
    world.z = point->z;
    world.w = 1.0f;
    Vfpu_Mat4TransformVec4(&moved, &toBox, &world);
    if (moved.w != 0.0f) {
        local.x = moved.x / moved.w;
        local.y = moved.y / moved.w;
        local.z = moved.z / moved.w;
    } else {
        local.x = moved.x;
        local.y = moved.y;
        local.z = moved.z;
    }
    if (local.x >= low->x && local.y >= low->y && local.z >= low->z && local.x <= high->x && local.y <= high->y &&
        local.z <= high->z) {
        return 1;
    }
    return 0;
}

float Box_GetDistance(Vec4 *pos, Vec4 *low, Vec4 *high, Mat4A *box)
{
    float sum = 0.0f;
    Mat4 toBox;
    Vec4 local;
    Vec4 *localPtr = &local;
    if (box) {
        Mat4 inverse;
        Vec4 moved;
        Vec4 world;
        Mat4_Inverse(&inverse, box);
        toBox = inverse;
        world.x = pos->x;
        world.y = pos->y;
        world.z = pos->z;
        world.w = 1.0f;
        Vfpu_Mat4TransformVec4(&moved, &toBox, &world);
        if (moved.w != 0.0f) {
            local.x = moved.x / moved.w;
            local.y = moved.y / moved.w;
            local.z = moved.z / moved.w;
        } else {
            local.x = moved.x;
            local.y = moved.y;
            local.z = moved.z;
        }
    } else {
        memcpy(localPtr, pos, sizeof(Vec4));
    }
    if (local.x < low->x)
        sum += (local.x - low->x) * (local.x - low->x);
    if (local.x > high->x)
        sum += (local.x - high->x) * (local.x - high->x);
    if (local.y < low->y)
        sum += (local.y - low->y) * (local.y - low->y);
    if (local.y > high->y)
        sum += (local.y - high->y) * (local.y - high->y);
    if (local.z < low->z)
        sum += (local.z - low->z) * (local.z - low->z);
    if (local.z > high->z)
        sum += (local.z - high->z) * (local.z - high->z);
    return sqrt(sum);
}
