#ifndef GAME_COLLISION_H
#define GAME_COLLISION_H

#include "game/vec.h"
#include "game/dlist.h"

enum CollisionFlag {
    COLLISION_HAS_MATRIX = 1,
    COLLISION_ENABLED = 2
};

// What a triangle stops; the casts only test triangles that have every bit of their mask.
enum CollisionAttribute {
    COLLISION_FLOOR = 1,
    COLLISION_WALL = 2,
    COLLISION_CAMERA = 4
};

enum SphereHit {
    SPHERE_HIT_NONE,
    SPHERE_HIT_FACE,
    SPHERE_HIT_EDGE
};

typedef struct Collision {
    void *data;
    unsigned int flags;
    char pad8[0x4];
    void *useGrid;
    Mat4 matrix;
    DListNode node;
    char pad5C[0x4];
} Collision;

typedef struct CollisionGroupEntry {
    int f0;
    int count;
    int *attrs;
} CollisionGroupEntry;

typedef struct CollisionCell {
    int count;
    int *tris;
} CollisionCell;

typedef struct CollisionMesh {
    int groupCount;
    int cellCount;
    int triCount;
    int vertexCount;
    CollisionGroupEntry *groups;
    CollisionCell *cells;
    void *triangles;
    Vec3WA *vertices;
    Vec3WA *normals;
    short width;
    short depth;
    float originX;
    float originZ;
} CollisionMesh;

typedef struct CollisionTriangle {
    union {
        int vertices[3];
        unsigned int flags;
    };
    int attributes;
    int group;
} CollisionTriangle;

#endif
