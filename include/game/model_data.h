#ifndef GAME_MODEL_DATA_H
#define GAME_MODEL_DATA_H

#include "game/vec.h"

typedef struct DrawRange {
    signed char strip;
    char pad1[0x3];
    int count;
    void *vertices;
} DrawRange;

typedef struct MeshBatch {
    int count;
    int type;
    int format;
    int parameter;
    DrawRange *ranges;
} MeshBatch;

typedef struct MeshGroup {
    int f0;
    int material;
    int count;
    MeshBatch *batches;
} MeshGroup;

typedef struct ModelMesh {
    char pad0[0x20];
    int count;
    int bone;
    MeshGroup *groups;
    unsigned int flags;
    char pad30[0x8];
} ModelMesh;

typedef struct ModelBone {
    char name[32];
    Mat4 correction;
    Mat4 local;
    int parent;
    int child;
    int sibling;
    Vec3 position;
    char padB8[0x8];
    Vec4 rotation;
    Vec3 scale;
    char padDC[0x4];
    short id;
    char padE2[0x2];
    void * fE4;
    char padE8[0x8];
} ModelBone;

typedef struct ModelShape {
    char name[32];
    char pad20[0xC];
    int material;
    char pad30[0xC];
} ModelShape;

typedef struct ModelMaterial {
    char name[32];
    void *texture;
    char pad24[0xC];
} ModelMaterial;

typedef struct ModelData {
    int boneCount;
    ModelBone *bones;
    int materialCount;
    ModelMaterial *materials;
    int shapeCount;
    ModelShape *shapes;
    int meshCount;
    ModelMesh *meshes;
    Vec3 boundsMin;
    Vec3 boundsMax;
    Vec3 center;
    float radius;
    int flags;
    char pad4C[0x4];
    void **textures;
} ModelData;

#endif
