#include "game/ref.h"
#include "game/addr.h"
#include "game/material_anim.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/material_key.h"
#include "game/model_data.h"
#include "game/tex_data_funcs.h"
#include "game/anim_timing.h"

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
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), anim);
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

void MaterialAnim_LoadAtHeapEnd(MaterialAnim *materialAnim, char *src)
{
    materialAnim->data = File_Load(src, FILE_AT_HEAP_END, 0, -1, 0, 0);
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

void MaterialAnim_FindKey(MaterialAnim *materialAnim, int i, float t, MaterialKey **out)
{
    MaterialTrack *track = &((MaterialAnimData *)materialAnim->data)->tracks[i];
    int j;
    MaterialKey *k;
    if (!track)
        return;
    k = &track->keys[track->keyCount - 1];
    j = track->keyCount - 1;
    while (j >= 0) {
        if (k->time <= t) {
            *out = k;
            break;
        }
        j--;
        k--;
    }
}

unsigned int MaterialAnim_GetValue(ModelTexture *anim, ModelTexture *name, UAddr *outValue, float time)
{
    int trackIndex;
    Addr key;

    if ((*((int *)anim) != 0) && (*(int *)AS_POINTER(*((int *)anim) + 0x10) != 0)) {
        key = 0;
        trackIndex = MaterialAnim_FindTrack((int *)anim, (char *)name);
        // Original bug: compares with the number of textures instead of tracks.
        if ((trackIndex != -1) && (trackIndex < *(int *)AS_POINTER(*((int *)anim) + 4))) {
            MaterialAnim_FindKey((MaterialAnim *)((int *)anim), trackIndex, time, (MaterialKey **)&key);
            if (key != 0) {
                *outValue = *(unsigned int *)AS_POINTER(
                    *(int *)AS_POINTER(*((int *)anim) + 0x10) + *(short *)(key + 4) * 0x30 + 0x20);
                return 1;
            }
        }
    }
    return 0;
}

int MaterialAnim_FindTrack(int *anim, char *name)
{
    MaterialAnimData *data = (MaterialAnimData *)AS_POINTER(*anim);
    if (data == 0 || name == 0) {
        return -1;
    }
    int index = 0;
    if (index < data->trackCount) {
        int offset = 0;
        do {
            if (strcmp((char *)data->tracks + offset, name) == 0) {
                return index;
            }
            data = (MaterialAnimData *)AS_POINTER(*anim);
            index++;
            offset += sizeof(MaterialTrack);
        } while (index < data->trackCount);
    }
    return -1;
}

void MaterialAnim_SetFlag(MaterialAnim *materialAnim, UAddr mask)
{
    materialAnim->flags |= mask;
}

void MaterialAnim_ClearFlag(MaterialAnim *materialAnim, UAddr mask)
{
    materialAnim->flags &= ~mask;
}

int MaterialAnim_HasFlag(MaterialAnim *materialAnim, UAddr mask)
{
    return (materialAnim->flags & mask) != 0;
}

#define FIX(T, f) ((f) = (T)((f) ? (int)(f) + (int)&(f) : 0))

void MaterialAnim_Relocate(MaterialAnim *anim)
{
    REF(MaterialAnimData) *header = (REF(MaterialAnimData) *)&anim->data;
    if (!((*header)->flags & ANIM_TIMING_RELOCATED)) {
        ModelTexture *textures;
        MaterialTrack *tracks;
        int i;
        FIX(ModelTexture *, (*header)->textures);
        FIX(MaterialTrack *, (*header)->tracks);
        textures = (*header)->textures;
        tracks = (*header)->tracks;
        for (i = 0; i < (*header)->trackCount; i++)
            FIX(MaterialKey *, tracks[i].keys);
        for (i = 0; i < (*header)->textureCount; i++)
            TexData_Relocate(&textures[i]);
        (*header)->flags |= ANIM_TIMING_RELOCATED;
    }
}
