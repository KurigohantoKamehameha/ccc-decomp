#include "game/model.h"
#include "game/model_parts.h"
#include "game/vec.h"
#include "game/model_data.h"
typedef unsigned int u32;

struct MatList {
    u32 *cmds;
    int f4;
};

struct Pack {
    ModelBoneSet *sets;
    int numSets;
    int size;
    u32 ****prims;
    MatList *mats;
};

extern "C" {
int Model_GetTexCmdCount(Model *, int);
int Model_GetMaterialCmdCount(Model *, int);
u32 *Model_EmitTextureImage(Model *, u32 *, int);
u32 *Model_BuildMaterialCmd(Model *, u32 *, int);
void *Heap3_NewArrayTagged(int, int);
void *Mem_NewArray(int);
void sceKernelDcacheWritebackRange(void *, int);
void Vfpu_Mat4Identity(Mat44A *);
int Model_BuildDrawLists(Model *);
}

union Bits {
    float f;
    u32 u;
};

#define CMD(op, v) ((u32)(op) << 24 | (v))
#define PUTF(p, op, v)                                                                                                 \
    {                                                                                                                  \
        Bits b;                                                                                                        \
        b.f = v;                                                                                                       \
        *p++ = b.u >> 8 | (op) << 24;                                                                                  \
    }
#define PUTM(p, op)                                                                                                    \
    PUTF(p, op, m.m[0][0])                                                                                             \
    PUTF(p, op, m.m[0][1]) PUTF(p, op, m.m[0][2]) PUTF(p, op, m.m[1][0]) PUTF(p, op, m.m[1][1]) PUTF(p, op, m.m[1][2]) \
        PUTF(p, op, m.m[2][0]) PUTF(p, op, m.m[2][1]) PUTF(p, op, m.m[2][2]) PUTF(p, op, m.m[3][0])                    \
            PUTF(p, op, m.m[3][1]) PUTF(p, op, m.m[3][2])
#define PUTADR(p, op, a)                                                                                               \
    {                                                                                                                  \
        *p++ = ((u32)(a) >> 24 & 0xF) << 16 | 0x10000000;                                                              \
        *p++ = ((u32)(a) & 0xFFFFFF) | (op) << 24;                                                                     \
    }
#define CALL(p, a) PUTADR(p, 0xA, a)

int Model_BuildDrawLists(Model *o)
{
    Pack *pack = ((Pack *)((ModelData *)o->data)->drawPack);
    int i, j, k;
    int cmdSize, size, partsSize;
    MeshGroup *sub;
    MeshBatch *prim = 0;
    u32 *p;
    o->flags |= 0x20;
    if (((ModelData *)o->data)->materialCount) {
        cmdSize = 0;
        if (((int)o->flags) & 0x100) {
            for (i = 0; i < ((ModelData *)o->data)->materialCount; i++)
                cmdSize += Model_GetTexCmdCount(o, i);
        } else {
            for (i = 0; i < ((ModelData *)o->data)->materialCount; i++)
                cmdSize += Model_GetMaterialCmdCount(o, i);
        }
        cmdSize *= 4;
        if (o->useTaggedHeap)
            o->materialBuffer = (void *)((u32 *)Heap3_NewArrayTagged(cmdSize, 1));
        else
            o->materialBuffer = (void *)((u32 *)Mem_NewArray(cmdSize));
        o->materialBufferSize = cmdSize;
        size = ((ModelData *)o->data)->materialCount * sizeof(ModelMaterialCmds);
        if (o->useTaggedHeap)
            o->materials = (void *)((ModelMaterialCmds *)Heap3_NewArrayTagged(size, 1));
        else
            o->materials = (void *)((ModelMaterialCmds *)Mem_NewArray(size));
        p = ((u32 *)o->materialBuffer);
        for (i = 0; i < ((ModelData *)o->data)->materialCount; i++) {
            ((ModelMaterialCmds *)o->materials)[i].commands = p;
            ((ModelMaterialCmds *)o->materials)[i].tween = (MaterialTween *)(0);
            ((ModelMaterialCmds *)o->materials)[i].flags = (((ModelData *)o->data)->materials[i].flags & 0x100) ? 2 : 0;
            if (((int)o->flags) & 0x100)
                p = Model_EmitTextureImage(o, p, i);
            else
                p = Model_BuildMaterialCmd(o, p, i);
            *p++ = CMD(0xB, 0);
            ((ModelMaterialCmds *)o->materials)[i].alpha = 0xFF;
        }
        sceKernelDcacheWritebackRange(((ModelMaterialCmds *)o->materials), o->materialBufferSize);
    }
    o->boneCount = pack->numSets;
    o->boneBufferSize = pack->size;
    if (!(((int)o->flags) & 0x18)) {
        o->boneCount += ((ModelData *)o->data)->meshCount;
        o->boneBufferSize += (((ModelData *)o->data)->meshCount * 15 - ((ModelData *)o->data)->meshCount) * 4;
    }
    if (o->boneCount) {
        Mat44A m;
        Vfpu_Mat4Identity(&m);
        if (o->useTaggedHeap) {
            o->bones = (void *)((ModelBoneCmds *)Heap3_NewArrayTagged(o->boneCount * sizeof(ModelBoneCmds), 1));
            o->boneBuffer = (void *)((u32 *)Heap3_NewArrayTagged(o->boneBufferSize, 1));
        } else {
            o->bones = (void *)((ModelBoneCmds *)Mem_NewArray(o->boneCount * sizeof(ModelBoneCmds)));
            o->boneBuffer = (void *)((u32 *)Mem_NewArray(o->boneBufferSize));
        }
        for (i = 0; i < pack->numSets; i++)
            ((ModelBoneCmds *)o->bones)[i].type = 0;
        for (; i < o->boneCount; i++)
            ((ModelBoneCmds *)o->bones)[i].type = 1;
        u32 *p = ((u32 *)o->boneBuffer);
        for (i = 0; i < o->boneCount; i++) {
            ModelBoneCmds *bone = &((ModelBoneCmds *)o->bones)[i];
            bone->commands = p;
            switch (bone->type) {
            case 0:
                for (j = 0; j < pack->sets[i].count; j++) {
                    *p++ = 0xFF000000;
                    *p++ = 0x2A000000 | j * 12;
                    PUTM(p, 0x2B)
                }
                break;
            case 1:
                *p++ = 0x3A000000;
                PUTM(p, 0x3B)
                break;
            }
            *p++ = CMD(0xB, 0);
        }
        sceKernelDcacheWritebackRange(((u32 *)o->boneBuffer), o->boneBufferSize);
    }
    size = 0;
    for (i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
        ModelMesh *part = &((ModelData *)o->data)->meshes[i];
        size += 2;
        if (!(((int)o->flags) & 0x18))
            size += 2;
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)o->flags) & 0x100)
                    size += 2;
                else if (((int)o->flags) & 0x800)
                    size += 2;
                else {
                    size += 2;
                    size += 2;
                }
            }
            for (k = 0; k < sub->count; k++) {
                prim = &sub->batches[k];
                if (prim->type != 0 && prim->type != 3 && prim->format)
                    size += 2;
                size += 2;
            }
        }
        if (!(((int)o->flags) & 0x18))
            size++;
    }
    if (((int)o->flags) & 0x18)
        size++;
    size = size * 4;
    o->partBufferSize = size;
    if (o->useTaggedHeap)
        o->partBuffer = (void *)((u32 *)Heap3_NewArrayTagged(size, 1));
    else
        o->partBuffer = (void *)((u32 *)Mem_NewArray(size));
    partsSize = ((ModelData *)o->data)->meshCount * sizeof(ModelPartCmds);
    if (o->useTaggedHeap)
        o->parts = (void *)((ModelPartCmds *)Heap3_NewArrayTagged(partsSize, 1));
    else
        o->parts = (void *)((ModelPartCmds *)Mem_NewArray(partsSize));
    p = ((u32 *)o->partBuffer);
    for (i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
        ModelMesh *part = &((ModelData *)o->data)->meshes[i];
        ((ModelPartCmds *)o->parts)[i].commands = p;
        ((ModelPartCmds *)o->parts)[i].flags = 0;
        ((ModelPartCmds *)o->parts)[i].tweens = (BoneTweens *)(0);
        PUTADR(p, 8, ((ModelPartCmds *)o->parts)[i].commands + 2)
        if (!(((int)o->flags) & 0x18))
            CALL(p, ((ModelBoneCmds *)o->bones)[i + pack->numSets].commands)
        for (j = 0; j < part->count; j++) {
            sub = &part->groups[j];
            if (sub->material != -1) {
                if (((int)o->flags) & 0x100)
                    CALL(p, ((ModelMaterialCmds *)o->materials)[sub->material].commands)
                else if (((int)o->flags) & 0x800)
                    CALL(p, ((ModelMaterialCmds *)o->materials)[sub->material].commands)
                else {
                    CALL(p, ((ModelMaterialCmds *)o->materials)[sub->material].commands)
                    CALL(p, pack->mats[sub->material].cmds)
                }
            }
            for (k = 0; k < sub->count; k++) {
                prim = &sub->batches[k];
                if (prim->type != 0 && prim->type != 3 && prim->format) {
                    for (int s = 0; s < pack->numSets; s++) {
                        ModelBoneSet *set = &pack->sets[s];
                        if (set->count == prim->format) {
                            int b;
                            for (b = 0; b < set->count; b++)
                                if (set->bones[b] != ((int *)prim->parameter)[b])
                                    break;
                            if (b == set->count) {
                                CALL(p, ((ModelBoneCmds *)o->bones)[s].commands)
                                break;
                            }
                        }
                    }
                }
                CALL(p, pack->prims[i][j][k])
            }
        }
        ((ModelPartCmds *)o->parts)[i].end = p;
        if (!(((int)o->flags) & 0x18))
            *p++ = CMD(0xB, 0);
    }
    if (((int)o->flags) & 0x18)
        *p++ = CMD(0xB, 0);
    sceKernelDcacheWritebackRange(((u32 *)o->partBuffer), o->partBufferSize);
    return 1;
}
