#include "turn_kinds.h"

#ifdef TURNS_FILES

#include <string.h>

#define MODEL_SIZE 0x54
#define BONE_SIZE 0xF0
#define TEXTURE_SIZE 0x30
#define MATERIAL_SIZE 0x3C
#define MESH_SIZE 0x38
#define GROUP_SIZE 0x10
#define BATCH_SIZE 0x14
#define RANGE_SIZE 0xC
#define SHORT_NAME 0x20
#define LONG_NAME 0x28

enum {
    MOTION_PACKED = 1,
    MOTION_KEYS = 4
};

enum {
    LAYOUT_LONG_KEYS = 2
};

// The kinds of vertices a model can have (D_08A29930): the words of each, and the weights in
// front of them, two in a word
static const struct {
    int words;
    int weights;
} s_Vertices[8] = {{8, 0}, {9, 8}, {8, 8}, {9, 0}, {5, 0}, {6, 8}, {5, 8}, {6, 0}};

// From the eighth on, eight kinds each that only differ in the number of weights
static const int s_WeightedWords[4] = {9, 8, 6, 5};

enum {
    FIRST_WEIGHTED = 8,
    VERTEX_KINDS = 40
};

static void TurnVertices(TurnFile *file, int at, int count, int kind)
{
    int words, weights;
    if (kind < 0 || kind >= VERTEX_KINDS) {
        file->wrong = 1;
        return;
    }
    words = kind < FIRST_WEIGHTED ? s_Vertices[kind].words : s_WeightedWords[(kind - FIRST_WEIGHTED) / 8];
    weights = kind < FIRST_WEIGHTED ? s_Vertices[kind].weights : kind % 8 + 1;
    for (; count > 0 && !file->wrong; count--) {
        Turn_Halves(file, at, weights);
        at += (weights + 1) / 2 * 4;
        Turn_Words(file, at, words);
        at += words * 4;
    }
}

static void TurnMesh(TurnFile *file, int mesh)
{
    const int groupCount = Turn_Get4(file, mesh + 0x20);
    int group, batch, range;
    int i, j, k;
    Turn_Bytes(file, mesh, SHORT_NAME);
    group = Turn_Pointer(file, mesh + 0x28);
    Turn_Words(file, mesh + SHORT_NAME, (MESH_SIZE - SHORT_NAME) / 4);
    for (i = 0; i < groupCount && !file->wrong; i++, group += GROUP_SIZE) {
        const int batchCount = Turn_Get4(file, group + 8);
        batch = Turn_Pointer(file, group + 0xC);
        Turn_Words(file, group, GROUP_SIZE / 4);
        for (j = 0; j < batchCount && !file->wrong; j++, batch += BATCH_SIZE) {
            const int rangeCount = Turn_Get4(file, batch);
            const int type = Turn_Get4(file, batch + 4);
            const int boneCount = Turn_Get4(file, batch + 8);
            const int bones = Turn_Pointer(file, batch + 0xC);
            range = Turn_Pointer(file, batch + 0x10);
            Turn_Words(file, batch, BATCH_SIZE / 4);
            if (bones)
                Turn_Words(file, bones, boneCount);
            for (k = 0; k < rangeCount && !file->wrong; k++, range += RANGE_SIZE) {
                const int count = Turn_Get4(file, range + 4);
                const int vertices = Turn_Pointer(file, range + 8);
                Turn_Bytes(file, range, 4);
                Turn_Words(file, range + 4, 1);
                TurnVertices(file, vertices, count, type);
            }
        }
    }
}

void Turn_Model(TurnFile *file)
{
    const int boneCount = Turn_Get4(file, 0);
    const int textureCount = Turn_Get4(file, 8);
    const int materialCount = Turn_Get4(file, 0x10);
    const int meshCount = Turn_Get4(file, 0x18);
    const int bones = Turn_Pointer(file, 4);
    const int textures = Turn_Pointer(file, 0xC);
    const int materials = Turn_Pointer(file, 0x14);
    const int meshes = Turn_Pointer(file, 0x1C);
    int i;
    Turn_Words(file, 0, MODEL_SIZE / 4);
    for (i = 0; i < boneCount && !file->wrong; i++) {
        const int bone = bones + i * BONE_SIZE;
        Turn_Bytes(file, bone, SHORT_NAME);
        Turn_Halves(file, bone + 0xE0, 2);
        Turn_Words(file, bone + SHORT_NAME, (BONE_SIZE - SHORT_NAME) / 4);
    }
    for (i = 0; i < textureCount && !file->wrong; i++) {
        const int texture = textures + i * TEXTURE_SIZE;
        const int pixels = Turn_Pointer(file, texture + SHORT_NAME);
        Turn_Bytes(file, texture, SHORT_NAME);
        Turn_Words(file, texture + SHORT_NAME, (TEXTURE_SIZE - SHORT_NAME) / 4);
        if (pixels)
            Turn_TextureAt(file, pixels);
    }
    for (i = 0; i < materialCount && !file->wrong; i++) {
        Turn_Bytes(file, materials + i * MATERIAL_SIZE, SHORT_NAME);
        Turn_Words(file, materials + i * MATERIAL_SIZE + SHORT_NAME, (MATERIAL_SIZE - SHORT_NAME) / 4);
    }
    for (i = 0; i < meshCount && !file->wrong; i++)
        TurnMesh(file, meshes + i * MESH_SIZE);
    // Commands for the graphics chip, pointers to them, and boxes that no pointer leads to
    Turn_Rest(file, MODEL_SIZE, file->size);
}

void Turn_Motion(TurnFile *file)
{
    const int partCount = Turn_Get4(file, 4);
    const int flags = Turn_Get4(file, 0x10);
    int part = Turn_Pointer(file, 0xC);
    int i;
    Turn_Words(file, 0, 6);
    for (i = 0; i < partCount && !file->wrong; i++, part += 0x50) {
        const int positionCount = Turn_Get4(file, part + 0x34);
        const int rotationCount = Turn_Get4(file, part + 0x38);
        const int scaleCount = Turn_Get4(file, part + 0x3C);
        const int positions = Turn_Pointer(file, part + 0x40);
        const int rotations = Turn_Pointer(file, part + 0x44);
        const int scales = Turn_Pointer(file, part + 0x48);
        Turn_Bytes(file, part, SHORT_NAME);
        Turn_Halves(file, part + 0x28, 2);
        Turn_Words(file, part + SHORT_NAME, (0x50 - SHORT_NAME) / 4);
        if (positions)
            Turn_Words(file, positions, positionCount * (flags & MOTION_KEYS ? 4 : 3));
        if (rotations && flags & MOTION_KEYS)
            Turn_Halves(file, rotations, rotationCount * 5);
        else if (rotations && flags & MOTION_PACKED)
            Turn_Halves(file, rotations, rotationCount * 4);
        else if (rotations)
            Turn_Words(file, rotations, rotationCount * 4);
        if (scales && flags & MOTION_KEYS)
            Turn_Halves(file, scales, scaleCount * 4);
        else if (scales && flags & MOTION_PACKED)
            Turn_Halves(file, scales, scaleCount * 3);
        else if (scales)
            Turn_Words(file, scales, scaleCount * 3);
    }
}

// The lengths of all tracks, then the keys of all
void Turn_LayoutMotion(TurnFile *file)
{
    const int keyWords = Turn_Get2(file, 0) & LAYOUT_LONG_KEYS ? 13 : 10;
    const int trackCount = Turn_Get4(file, 4);
    int keys = 0x10 + trackCount * 8;
    int i;
    Turn_Halves(file, 0, 2);
    Turn_Words(file, 4, 3 + trackCount * 2);
    for (i = 0; i < trackCount && !file->wrong; i++) {
        const int keyCount = Turn_Get4(file, 0x10 + i * 8);
        Turn_Words(file, keys, keyCount * keyWords);
        keys += keyCount * keyWords * 4;
    }
    Turn_Rest(file, keys, file->size);
}

void Turn_UvAnim(TurnFile *file)
{
    const int count = Turn_Get4(file, 8);
    int track = Turn_Pointer(file, 0xC);
    int i;
    Turn_Words(file, 0, 5);
    for (i = 0; i < count && !file->wrong; i++, track += 0x4C) {
        const int keyCount = Turn_Get4(file, track + 0x44);
        const int keys = Turn_Pointer(file, track + 0x48);
        Turn_Bytes(file, track, 0x40);
        Turn_Words(file, track + 0x40, 3);
        Turn_Words(file, keys, keyCount * 4);
    }
}

void Turn_ColorAnim(TurnFile *file)
{
    const int count = Turn_Get4(file, 8);
    int track = Turn_Pointer(file, 0xC);
    int i;
    Turn_Words(file, 0, 4);
    for (i = 0; i < count && !file->wrong; i++, track += 0x30) {
        const int keyCount = Turn_Get4(file, track + 0x24);
        const int keys = Turn_Pointer(file, track + 0x2C);
        Turn_Bytes(file, track, SHORT_NAME);
        Turn_Bytes(file, track + 0x28, 4);
        Turn_Words(file, track + SHORT_NAME, 4);
        Turn_Words(file, keys, keyCount * 5);
    }
}

void Turn_MaterialAnim(TurnFile *file)
{
    const int trackCount = Turn_Get4(file, 0);
    const int textureCount = Turn_Get4(file, 4);
    int texture = Turn_Pointer(file, 0x10);
    int track = Turn_Pointer(file, 0x14);
    int i, j;
    Turn_Words(file, 0, 6);
    for (i = 0; i < textureCount && !file->wrong; i++, texture += TEXTURE_SIZE) {
        const int pixels = Turn_Pointer(file, texture + SHORT_NAME);
        Turn_Bytes(file, texture, SHORT_NAME);
        Turn_Words(file, texture + SHORT_NAME, 4);
        if (pixels)
            Turn_TextureAt(file, pixels);
    }
    for (i = 0; i < trackCount && !file->wrong; i++, track += 0x30) {
        const int keyCount = Turn_Get4(file, track + SHORT_NAME);
        const int keys = Turn_Pointer(file, track + 0x28);
        Turn_Bytes(file, track, SHORT_NAME);
        Turn_Words(file, track + SHORT_NAME, 4);
        // The game reads the number of the texture as a short.
        for (j = 0; j < keyCount && !file->wrong; j++) {
            Turn_Halves(file, keys + j * 12 + 4, 2);
            Turn_Words(file, keys + j * 12, 3);
        }
    }
}

void Turn_Camera(TurnFile *file)
{
    int i;
    for (i = 0; i < 11; i++) {
        const int count = Turn_Get4(file, i * 12 + 4);
        const int keys = Turn_Pointer(file, i * 12 + 8);
        if (keys)
            Turn_Words(file, keys, count * 2);
    }
    Turn_Words(file, 0, 35);
}

#endif
