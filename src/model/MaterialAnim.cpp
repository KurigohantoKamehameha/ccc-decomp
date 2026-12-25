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

void MaterialAnim_Dtor(void *anim, int flag)
{
    if (anim) {
        MaterialAnim_Release((MaterialAnim *)anim);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), anim);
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

unsigned int MaterialAnim_GetValue(float time, ModelTexture *anim, ModelTexture *name, unsigned int *outValue)
{
    int trackIndex;
    int key;

    if ((*((int *)anim) != 0) && (*(int *)(*((int *)anim) + 0x10) != 0)) {
        key = 0;
        trackIndex = MaterialAnim_FindTrack((int *)anim, (char *)name);
        if ((trackIndex != -1) && (trackIndex < *(int *)(*((int *)anim) + 4))) {
            MaterialAnim_FindKey((MaterialAnim *)((int *)anim), trackIndex, time, (MaterialKey **)&key);
            if (key != 0) {
                *outValue = *(unsigned int *)(*(int *)(*((int *)anim) + 0x10) + *(short *)(key + 4) * 0x30 + 0x20);
                return 1;
            }
        }
    }
    return 0;
}

int MaterialAnim_FindTrack(int *anim, char *name)
{
    int cmp;
    int *data;
    int offset;
    int index;

    data = (int *)*anim;
    if ((data == (int *)0x0) || (name == (char *)0x0)) {
        return -1;
    }
    index = 0;
    if (index < *data) {
        offset = 0;
        do {
            cmp = strcmp((char *)(data[5] + offset), name);
            if (cmp == 0) {
                return index;
            }
            data = (int *)*anim;
            index = index + 1;
            offset = offset + 0x30;
        } while (index < *data);
    }
    return -1;
}

void MaterialAnim_SetFlag(MaterialAnim *materialAnim, unsigned int mask)
{
    materialAnim->flags |= mask;
}

void MaterialAnim_ClearFlag(MaterialAnim *materialAnim, unsigned int mask)
{
    materialAnim->flags &= ~mask;
}

int MaterialAnim_HasFlag(MaterialAnim *materialAnim, unsigned int mask)
{
    return (materialAnim->flags & mask) != 0;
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

void MaterialAnim_Relocate(MaterialAnim *anim)
{
    H **header = (H **)anim;
    if (!((*header)->flags & 1)) {
        RelocateB *b;
        RelocateA *a;
        int i;
        FIX((*header)->b);
        FIX((*header)->a);
        b = (RelocateB *)(*header)->b;
        a = (RelocateA *)(*header)->a;
        for (i = 0; i < (*header)->na; i++)
            FIX(a[i].ref);
        for (i = 0; i < (*header)->nb; i++)
            TexData_Relocate(&b[i]);
        (*header)->flags |= 1;
    }
}
