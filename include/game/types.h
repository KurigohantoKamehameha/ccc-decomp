#ifndef GAME_TYPES_H
#define GAME_TYPES_H

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mat4 {
    float m[16];
} Mat4;

typedef struct Color {
    unsigned char r, g, b, a;
} Color;

typedef struct Pmf {
    short delta;
    short index;
    void *fn;
} Pmf;

typedef struct StateProp {
    Pmf cur;
    Pmf prev;
    int phase;
} StateProp;

#endif
