#ifndef GAME_VEC_COPY_H
#define GAME_VEC_COPY_H

#include "game/vec.h"

#if defined(__GNUC__) || !defined(__SNC__)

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

struct Point2 {
    float x, y;
    Point2() {}
    Point2(float px, float py) : x(px), y(py) {}
};

struct Size2 {
    float w, h;
    Size2() {}
    Size2(float pw, float ph) : w(pw), h(ph) {}
};

struct __attribute__((aligned(16))) Pos2 {
    float x, y;
    Pos2() {}
    Pos2(float px, float py) { x = px; y = py; }
};

struct __attribute__((aligned(16))) Pos2W {
    float x, y;
    int z, w;
    Pos2W() {}
    Pos2W(float px, float py) { x = px; y = py; }
};

struct __attribute__((aligned(16))) Pos3 {
    float x, y, z;
    Pos3() {}
    Pos3(float px, float py, float pz) { x = px; y = py; z = pz; }
};

struct __attribute__((aligned(16))) Pos3W {
    float x, y, z;
    int w;
    Pos3W() {}
    Pos3W(float px, float py, float pz) : x(px), y(py), z(pz) {}
    Pos3W(const Pos3W &o) : x(o.x), y(o.y), z(o.z) {}
};

#endif

#endif
