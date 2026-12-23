#ifndef GAME_VEC_H
#define GAME_VEC_H

typedef struct Vec2 {
    float x, y;
} Vec2;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Vec2W {
    float x, y;
    int z, w;
} Vec2W;

typedef struct Vec3W {
    float x, y, z;
    int w;
} Vec3W;

typedef struct Mat4 {
    float m[16];
} Mat4;

typedef struct Mat44 {
    float m[4][4];
} Mat44;

#if defined(__GNUC__) || !defined(__SNC__)
typedef struct __attribute__((aligned(16))) Vec2A {
    float x, y;
} Vec2A;

typedef struct __attribute__((aligned(16))) Vec3A {
    float x, y, z;
} Vec3A;

typedef struct __attribute__((aligned(16))) Vec4A {
    float x, y, z, w;
} Vec4A;

typedef struct __attribute__((aligned(16))) Vec2WA {
    float x, y;
    int z, w;
} Vec2WA;

typedef struct __attribute__((aligned(16))) Vec3WA {
    float x, y, z;
    int w;
} Vec3WA;

typedef struct __attribute__((aligned(16))) Mat4A {
    float m[16];
} Mat4A;

typedef struct __attribute__((aligned(16))) Mat44A {
    float m[4][4];
} Mat44A;
#else
typedef struct Vec2A {
    float x, y;
    int pad[2];
} Vec2A;

typedef struct Vec3A {
    float x, y, z;
    int pad;
} Vec3A;

typedef struct Vec4A {
    float x, y, z, w;
} Vec4A;

typedef struct Vec2WA {
    float x, y;
    int z, w;
} Vec2WA;

typedef struct Vec3WA {
    float x, y, z;
    int w;
} Vec3WA;

typedef struct Mat4A {
    float m[16];
} Mat4A;

typedef struct Mat44A {
    float m[4][4];
} Mat44A;
#endif

#endif
