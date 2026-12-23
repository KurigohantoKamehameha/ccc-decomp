#ifndef GAME_VEC_COPY_H
#define GAME_VEC_COPY_H

struct __attribute__((aligned(16))) Vec3Copy {
    float x, y, z, w;
    Vec3Copy() {}
    Vec3Copy(const Vec3Copy &o) : x(o.x), y(o.y), z(o.z) {}
    Vec3Copy &operator=(const Vec3Copy &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct __attribute__((aligned(16))) Vec2Zero {
    float x;
    float y;
    Vec2Zero() { x = 0.0f; y = 0.0f; }
};

#endif
