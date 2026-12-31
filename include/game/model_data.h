#ifndef GAME_MODEL_DATA_H
#define GAME_MODEL_DATA_H

#include "game/ref.h"
#include "game/vec.h"

enum ModelDataFlag {
    MODEL_DATA_HAS_DRAW_PACK = 1,
    MODEL_DATA_RELOCATED = 2,
    MODEL_DATA_OWN_TEXTURES = 4
};

enum MeshFlag {
    MESH_HIDDEN = 1
};

enum MaterialFlag {
    MATERIAL_TWO_SIDED = 1,
    MATERIAL_ADDITIVE = 8,
    MATERIAL_SUBTRACTIVE = 0x10,
    MATERIAL_NEAREST_MIN = 0x20,
    MATERIAL_NEAREST_MAG = 0x40,
    MATERIAL_NO_DEPTH_WRITE = 0x80,
    MATERIAL_TRANSPARENT = 0x100,
    MATERIAL_NO_FOG = 0x200,
    MATERIAL_CLAMP_U = 0x400,
    MATERIAL_CLAMP_V = 0x800
};

typedef struct DrawRange {
    signed char strip;
    char pad1[0x3];
    int count;
    REF(void) vertices;
} DrawRange;

typedef struct MeshBatch {
    int count;
    int type;
    int format;
    int parameter;
    REF(DrawRange) ranges;
} MeshBatch;

typedef struct MeshGroup {
    int f0;
    int material;
    int count;
    REF(MeshBatch) batches;
} MeshGroup;

typedef struct ModelMesh {
    char name[32];
    int count;
    int bone;
    REF(MeshGroup) groups;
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
    int flags;
    short id;
    char padE2[0x2];
    int nextSibling;
    char padE8[0x8];
} ModelBone;

typedef struct ModelTexture {
    char name[32];
    REF(void) texture;
    char pad24[0xC];
} ModelTexture;

typedef struct ModelMaterial {
    char name[32];
    unsigned int diffuse;
    unsigned int specular;
    char pad28[0x4];
    int texture;
    unsigned int flags;
    char pad34[0x8];
} ModelMaterial;

typedef struct ModelData {
    int boneCount;
    REF(ModelBone) bones;
    int textureCount;
    REF(ModelTexture) textures;
    int materialCount;
    REF(ModelMaterial) materials;
    int meshCount;
    REF(ModelMesh) meshes;
    Vec3 boundsMin;
    Vec3 boundsMax;
    Vec3 center;
    float radius;
    int flags;
    REF(struct ModelDrawPack) drawPack;
    REF(REF(void)) textureResources;
} ModelData;

typedef struct ModelBoneSet {
    int count;
    REF(int) bones;
} ModelBoneSet;

typedef struct ModelMatCmdList {
    REF(unsigned int) cmds;
    int f4;
} ModelMatCmdList;

typedef struct ModelDrawPack {
    REF(ModelBoneSet) sets;
    int numSets;
    int size;
    REF(REF(REF(REF(unsigned int)))) prims;
    REF(ModelMatCmdList) mats;
} ModelDrawPack;

#endif
