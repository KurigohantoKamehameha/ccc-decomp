#include "game/material_anim.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/material_key.h"
#include "game/tex_data_funcs.h"

MaterialAnim *MaterialAnim_Ctor(MaterialAnim *materialAnim)
{
    materialAnim->data = 0;
    materialAnim->f4 = -1;
    materialAnim->flags = 0;
    return materialAnim;
}

void MaterialAnim_Dtor(void *r, int flag)
{
    if (r) {
        MaterialAnim_Release((MaterialAnim *)r);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), r);
    }
}

void MaterialAnim_Release(MaterialAnim *materialAnim)
{
    if (materialAnim->data) {
        File_Free(materialAnim->data);
        materialAnim->data = 0;
    }
}

void MaterialAnim_LoadFile(MaterialAnim *materialAnim, char *src)
{
    materialAnim->data = File_Load(src, 0, 0, -1, 0, 0);
    MaterialAnim_Relocate(materialAnim);
}

void MaterialAnim_LoadFileMode4(MaterialAnim *materialAnim, char *src)
{
    materialAnim->data = File_Load(src, 4, 0, -1, 0, 0);
    MaterialAnim_Relocate(materialAnim);
}

int MaterialAnim_SetData(MaterialAnim *materialAnim, MaterialAnimData *materialAnimData)
{
    if (!materialAnimData)
        return 0;
    materialAnim->data = materialAnimData;
    MaterialAnim_Relocate(materialAnim);
    return 1;
}

float MaterialAnim_GetLength(MaterialAnim *materialAnim)
{
    if (!((MaterialAnimData *)materialAnim->data))
        return 0.0f;
    return ((MaterialAnimData *)materialAnim->data)->length - 1.0f;
}

struct A {
    char p[0x20];
    int n;
    int q;
    struct MaterialKey *k;
    char r[4];
};

struct B {
    char p[0x14];
    struct A *a;
};

void MaterialAnim_FindKey(MaterialAnim *materialAnim, int i, float t, MaterialKey **out)
{
    struct A *a = &((struct B *)materialAnim->data)->a[i];
    int j;
    struct MaterialKey *k;
    if (!a)
        return;
    k = &a->k[a->n - 1];
    j = a->n - 1;
    while (j >= 0) {
        if (k->time <= t) {
            *out = k;
            break;
        }
        j--;
        k--;
    }
}

unsigned int MaterialAnim_GetValue(
    float param_1, ModelTexture *modelTexture, ModelTexture *modelTexture2, unsigned int *param_4)
{
    int iVar1;
    int local_20;

    if ((*((int *)modelTexture) != 0) && (*(int *)(*((int *)modelTexture) + 0x10) != 0)) {
        local_20 = 0;
        iVar1 = MaterialAnim_FindTrack((int *)modelTexture, (char *)modelTexture2);
        if ((iVar1 != -1) && (iVar1 < *(int *)(*((int *)modelTexture) + 4))) {
            MaterialAnim_FindKey((MaterialAnim *)((int *)modelTexture), iVar1, param_1, (MaterialKey **)&local_20);
            if (local_20 != 0) {
                *param_4 =
                    *(unsigned int *)(*(int *)(*((int *)modelTexture) + 0x10) + *(short *)(local_20 + 4) * 0x30 + 0x20);
                return 1;
            }
        }
    }
    return 0;
}

int MaterialAnim_FindTrack(int *param_1, char *param_2)
{
    int iVar1;
    int *piVar2;
    int iVar3;
    int iVar4;

    piVar2 = (int *)*param_1;
    if ((piVar2 == (int *)0x0) || (param_2 == (char *)0x0)) {
        return -1;
    }
    iVar4 = 0;
    if (iVar4 < *piVar2) {
        iVar3 = 0;
        do {
            iVar1 = strcmp((char *)(piVar2[5] + iVar3), param_2);
            if (iVar1 == 0) {
                return iVar4;
            }
            piVar2 = (int *)*param_1;
            iVar4 = iVar4 + 1;
            iVar3 = iVar3 + 0x30;
        } while (iVar4 < *piVar2);
    }
    return -1;
}

void MaterialAnim_SetFlag(MaterialAnim *materialAnim, unsigned int m)
{
    materialAnim->flags |= m;
}

void MaterialAnim_ClearFlag(MaterialAnim *materialAnim, unsigned int m)
{
    materialAnim->flags &= ~m;
}

int MaterialAnim_HasFlag(MaterialAnim *materialAnim, unsigned int m)
{
    return (materialAnim->flags & m) != 0;
}

typedef struct RelocateA {
    char pad[0x28];
    int ref;
    int pad1;
} RelocateA;

typedef struct RelocateB {
    char pad[0x30];
} RelocateB;

typedef struct H {
    int na;
    int nb;
    int pad;
    unsigned int flags;
    int b;
    int a;
} H;

#define FIX(f) ((f) = (f) ? (f) + (int)&(f) : 0)

void MaterialAnim_Relocate(MaterialAnim *ppArg)
{
    H **pp = (H **)ppArg;
    if (!((*pp)->flags & 1)) {
        RelocateB *b;
        RelocateA *a;
        int i;
        FIX((*pp)->b);
        FIX((*pp)->a);
        b = (RelocateB *)(*pp)->b;
        a = (RelocateA *)(*pp)->a;
        for (i = 0; i < (*pp)->na; i++)
            FIX(a[i].ref);
        for (i = 0; i < (*pp)->nb; i++)
            TexData_Relocate(&b[i]);
        (*pp)->flags |= 1;
    }
}
