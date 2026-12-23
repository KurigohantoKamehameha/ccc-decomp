#include "game/vec.h"

typedef unsigned int u32;
struct Mat { char pad0[0x30]; int flags; char pad34[8]; };
struct Prim { int f0, type, numBones; int *bones; int f10; };
struct Sub { int f0, mat, numPrims; Prim *prims; };
struct Part { char pad0[0x20]; int numSubs; int f24; Sub *subs; char pad2C[0xC]; };
struct BoneSet { int num; int *bones; };
struct MatList { u32 *cmds; int f4; };
struct Pack { BoneSet *sets; int numSets; int size; u32 ****prims; MatList *mats; };
struct Mdl { char pad0[0x10]; int numMats; Mat *mats; int numParts; Part *parts; char pad20[0x2C]; Pack *pack; };
struct BoneCmd { int type; u32 *cmds; };
struct PartCmd { u32 *begin, *end; int f8, fC; };
struct MatCmd { u32 *cmds; int kind; int f8; unsigned char alpha; };
struct Obj { int flags; Mdl *mdl; char pad8[0x1EC]; BoneCmd *bones; int numBones; u32 *boneBuf; int boneSize; PartCmd *parts; u32 *partBuf; int partSize; MatCmd *mats; u32 *matBuf; int matSize; char pad21C[0xC]; unsigned char useHeap; };
extern "C" {
int Model_GetTexCmdCount(Obj *, int);
int Model_GetMaterialCmdCount(Obj *, int);
u32 *Model_EmitTextureImage(Obj *, u32 *, int);
u32 *Model_BuildMaterialCmd(Obj *, u32 *, int);
void *Heap3_NewArrayTagged(int, int);
void *Mem_NewArray(int);
void sceKernelDcacheWritebackRange(void *, int);
void Vfpu_Mat4Identity(Mat44A *);
int Model_BuildDrawLists(Obj *);
}
union Bits { float f; u32 u; };
#define CMD(op, v) ((u32)(op) << 24 | (v))
#define PUTF(p, op, v) { Bits b; b.f = v; *p++ = b.u >> 8 | (op) << 24; }
#define PUTM(p, op) \
    PUTF(p, op, m.m[0][0]) PUTF(p, op, m.m[0][1]) PUTF(p, op, m.m[0][2]) \
    PUTF(p, op, m.m[1][0]) PUTF(p, op, m.m[1][1]) PUTF(p, op, m.m[1][2]) \
    PUTF(p, op, m.m[2][0]) PUTF(p, op, m.m[2][1]) PUTF(p, op, m.m[2][2]) \
    PUTF(p, op, m.m[3][0]) PUTF(p, op, m.m[3][1]) PUTF(p, op, m.m[3][2])
#define PUTADR(p, op, a) { *p++ = ((u32)(a) >> 24 & 0xF) << 16 | 0x10000000; *p++ = ((u32)(a) & 0xFFFFFF) | (op) << 24; }
#define CALL(p, a) PUTADR(p, 0xA, a)
int Model_BuildDrawLists(Obj *o) {
    Pack *pack = o->mdl->pack;
    int i, j, k;
    int cmdSize, size, partsSize;
    Sub *sub;
    Prim *prim = 0;
    u32 *p;
    o->flags |= 0x20;
    if (o->mdl->numMats) {
        cmdSize = 0;
        if (o->flags & 0x100) {
            for (i = 0; i < o->mdl->numMats; i++) cmdSize += Model_GetTexCmdCount(o, i);
        } else {
            for (i = 0; i < o->mdl->numMats; i++) cmdSize += Model_GetMaterialCmdCount(o, i);
        }
        cmdSize *= 4;
        if (o->useHeap) o->matBuf = (u32 *)Heap3_NewArrayTagged(cmdSize, 1);
        else o->matBuf = (u32 *)Mem_NewArray(cmdSize);
        o->matSize = cmdSize;
        size = o->mdl->numMats * sizeof(MatCmd);
        if (o->useHeap) o->mats = (MatCmd *)Heap3_NewArrayTagged(size, 1);
        else o->mats = (MatCmd *)Mem_NewArray(size);
        p = o->matBuf;
        for (i = 0; i < o->mdl->numMats; i++) {
            o->mats[i].cmds = p;
            o->mats[i].f8 = 0;
            o->mats[i].kind = (o->mdl->mats[i].flags & 0x100) ? 2 : 0;
            if (o->flags & 0x100) p = Model_EmitTextureImage(o, p, i);
            else p = Model_BuildMaterialCmd(o, p, i);
            *p++ = CMD(0xB, 0);
            o->mats[i].alpha = 0xFF;
        }
        sceKernelDcacheWritebackRange(o->mats, o->matSize);
    }
    o->numBones = pack->numSets;
    o->boneSize = pack->size;
    if (!(o->flags & 0x18)) {
        o->numBones += o->mdl->numParts;
        o->boneSize += (o->mdl->numParts * 15 - o->mdl->numParts) * 4;
    }
    if (o->numBones) {
        Mat44A m;
        Vfpu_Mat4Identity(&m);
        if (o->useHeap) {
            o->bones = (BoneCmd *)Heap3_NewArrayTagged(o->numBones * sizeof(BoneCmd), 1);
            o->boneBuf = (u32 *)Heap3_NewArrayTagged(o->boneSize, 1);
        } else {
            o->bones = (BoneCmd *)Mem_NewArray(o->numBones * sizeof(BoneCmd));
            o->boneBuf = (u32 *)Mem_NewArray(o->boneSize);
        }
        for (i = 0; i < pack->numSets; i++) o->bones[i].type = 0;
        for (; i < o->numBones; i++) o->bones[i].type = 1;
        u32 *p = o->boneBuf;
        for (i = 0; i < o->numBones; i++) {
            BoneCmd *bone = &o->bones[i];
            bone->cmds = p;
            switch (bone->type) {
            case 0:
                for (j = 0; j < pack->sets[i].num; j++) {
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
        sceKernelDcacheWritebackRange(o->boneBuf, o->boneSize);
    }
    size = 0;
    for (i = 0; i < o->mdl->numParts; i++) {
        Part *part = &o->mdl->parts[i];
        size += 2;
        if (!(o->flags & 0x18)) size += 2;
        for (j = 0; j < part->numSubs; j++) {
            sub = &part->subs[j];
            if (sub->mat != -1) {
                if (o->flags & 0x100) size += 2;
                else if (o->flags & 0x800) size += 2;
                else { size += 2; size += 2; }
            }
            for (k = 0; k < sub->numPrims; k++) {
                prim = &sub->prims[k];
                if (prim->type != 0 && prim->type != 3 && prim->numBones) size += 2;
                size += 2;
            }
        }
        if (!(o->flags & 0x18)) size++;
    }
    if (o->flags & 0x18) size++;
    size = size * 4;
    o->partSize = size;
    if (o->useHeap) o->partBuf = (u32 *)Heap3_NewArrayTagged(size, 1);
    else o->partBuf = (u32 *)Mem_NewArray(size);
    partsSize = o->mdl->numParts * sizeof(PartCmd);
    if (o->useHeap) o->parts = (PartCmd *)Heap3_NewArrayTagged(partsSize, 1);
    else o->parts = (PartCmd *)Mem_NewArray(partsSize);
    p = o->partBuf;
    for (i = 0; i < o->mdl->numParts; i++) {
        Part *part = &o->mdl->parts[i];
        o->parts[i].begin = p;
        o->parts[i].f8 = 0;
        o->parts[i].fC = 0;
        PUTADR(p, 8, o->parts[i].begin + 2)
        if (!(o->flags & 0x18)) CALL(p, o->bones[i + pack->numSets].cmds)
        for (j = 0; j < part->numSubs; j++) {
            sub = &part->subs[j];
            if (sub->mat != -1) {
                if (o->flags & 0x100) CALL(p, o->mats[sub->mat].cmds)
                else if (o->flags & 0x800) CALL(p, o->mats[sub->mat].cmds)
                else {
                    CALL(p, o->mats[sub->mat].cmds)
                    CALL(p, pack->mats[sub->mat].cmds)
                }
            }
            for (k = 0; k < sub->numPrims; k++) {
                prim = &sub->prims[k];
                if (prim->type != 0 && prim->type != 3 && prim->numBones) {
                    for (int s = 0; s < pack->numSets; s++) {
                        BoneSet *set = &pack->sets[s];
                        if (set->num == prim->numBones) {
                            int b;
                            for (b = 0; b < set->num; b++) if (set->bones[b] != prim->bones[b]) break;
                            if (b == set->num) {
                                CALL(p, o->bones[s].cmds)
                                break;
                            }
                        }
                    }
                }
                CALL(p, pack->prims[i][j][k])
            }
        }
        o->parts[i].end = p;
        if (!(o->flags & 0x18)) *p++ = CMD(0xB, 0);
    }
    if (o->flags & 0x18) *p++ = CMD(0xB, 0);
    sceKernelDcacheWritebackRange(o->partBuf, o->partSize);
    return 1;
}
