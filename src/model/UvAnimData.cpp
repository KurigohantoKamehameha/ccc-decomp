#include "game/byte_order.h"
#include "game/ref.h"
#include "game/addr.h"
#include "game/uv_anim_data.h"
#include "game/anim_timing.h"
#include "game/file_buffer_funcs.h"
#include "game/file_buffer_globals.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/math_funcs.h"
#include "game/particle_globals.h"
#include "game/uv_anim_data_funcs.h"
#include "game/uv_anim_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void *UvAnimData_Ctor(void *anim)
{
    UvAnimData *uvAnimData = (UvAnimData *)anim;
    FileBuffer_Ctor((FileBuffer *)uvAnimData);
    uvAnimData->data = 0;
    return uvAnimData;
}

void UvAnimData_Dtor(UvAnimData *uvAnimData, int flag)
{
    if (uvAnimData) {
        uvAnimData->vtable = FileBuffer_vtable;
        UvAnimData_Release(uvAnimData);
        FileBuffer_Dtor((FileBuffer *)uvAnimData, 0);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), uvAnimData);
    }
}

void UvAnimData_Release(UvAnimData *uvAnimData)
{
    if (((AnimTiming *)uvAnimData->data)) {
        File_Free((void *)(Addr)((AnimTiming *)uvAnimData->data));
        uvAnimData->data = (void *)0;
    }
}

void UvAnimData_LoadFile(UvAnimData *uvAnimData, char *src)
{
    uvAnimData->data = (void *)(File_Load(src, 0, 0, -1, 0, 0));
    UvAnimData_Relocate(uvAnimData);
}

void UvAnimData_LoadAtHeapEnd(UvAnimData *uvAnimData, char *src)
{
    uvAnimData->data = (void *)(File_Load(src, FILE_AT_HEAP_END, 0, -1, 0, 0));
    UvAnimData_Relocate(uvAnimData);
}

float UvAnimData_GetLength(UvAnimData *uvAnimData)
{
    AnimTiming *animTiming = ((AnimTiming *)uvAnimData->data);
    if (!animTiming)
        return 0.0f;
    return (animTiming->frameCount - 1.0f) * animTiming->frameTime;
}

struct UvAnimHeader {
    int pad;
    float rate;
    int trackCount;
    REF(UvAnimTrack) tracks;
};

void UvAnimData_FindKeys(UvAnimData *uvAnimData, int id, void *prev, void *next, float time)
{
    UvAnimHeader *anim = (UvAnimHeader *)uvAnimData->data;
    UvAnimTrack *track = 0;
    float rate = anim->rate;
    UvAnimKey *key;
    int i;
    for (i = 0; i < anim->trackCount; i++) {
        if (anim->tracks[i].id == id) {
            track = &anim->tracks[i];
            break;
        }
    }
    if (track == 0)
        return;
    key = track->keys;
    for (i = 0; i < track->keyCount; i++, key++) {
        if (!(rate * key->frame < time)) {
            if (i != 0) {
                *((UvAnimKey **)prev) = key - 1;
                *((UvAnimKey **)next) = key;
            } else {
                *((UvAnimKey **)next) = key;
                *((UvAnimKey **)prev) = key;
            }
            return;
        }
    }
}

extern "C" {
int UvAnimData_GetMatrix(UvAnimData *uvAnimData, int id, Mat44 *out, float time)
{
    AnimTiming *track = (AnimTiming *)uvAnimData->data;
    if (!track)
        return 0;
    {
        float z = 0.0f;
        float step = track->frameTime;
        Vec4 p;
        float rot = z;
        UvAnimKey *key = 0;
        UvAnimKey *nextKey = 0;
        UvAnimData_FindKeys(uvAnimData, id, &key, &nextKey, time);
        Vfpu_Mat4Identity(out);
        if (!key || !nextKey)
            return 0;
        {
            float rotMat[4];
            Vec2 d;
            Vec2 s;
            float ratio = Vfpu_Fabsf(nextKey->frame * step - time - step);
            if (ratio != 0.0f)
                ratio /= step;
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = 1.0f;
            if (key->rot != 0.0f || nextKey->rot != 0.0f)
                Math_Lerp(&rot, key->rot, nextKey->rot, ratio);
            if (key->x != 0.0f || nextKey->x != 0.0f)
                Math_Lerp(&p.x, key->x, nextKey->x, ratio);
            if (key->y != 0.0f || nextKey->y != 0.0f)
                Math_Lerp(&p.y, key->y, nextKey->y, ratio);
            Vfpu_Mat2Identity(rotMat);
            sceVfpuMatrix2RotZ(rotMat, rotMat, rot);
            s.x = p.x;
            s.y = p.y;
            Vfpu_Mat2TransformVec2(&d, rotMat, &s);
            out->m[3][0] = d.x;
            out->m[3][1] = d.y;
            return 1;
        }
    }
    return 0;
}
}

void UvAnimData_Relocate(UvAnimData *uvAnimData)
{
    if (!(((AnimTiming *)uvAnimData->data)->flags & ANIM_TIMING_RELOCATED)) {
        UvAnimTrack *entry;
        int i;
        Addr p = 0;
        if (((AnimTiming *)uvAnimData->data)->tracks)
            p = (Addr)((AnimTiming *)uvAnimData->data)->tracks + (Addr) & ((AnimTiming *)uvAnimData->data)->tracks;
        ((AnimTiming *)uvAnimData->data)->tracks = (void *)p;
        entry = (UvAnimTrack *)((AnimTiming *)uvAnimData->data)->tracks;
        for (i = 0; i < ((AnimTiming *)uvAnimData->data)->trackCount; i++) {
            Addr q = 0;
            if (entry[i].keys)
                q = (Addr)entry[i].keys + (Addr)&entry[i].keys;
            entry[i].keys = (UvAnimKey *)q;
        }
        ((AnimTiming *)uvAnimData->data)->flags |= ANIM_TIMING_RELOCATED;
    }
}

struct UvAnim {
    int a;
    BITS3(char, b0 : 2, active : 1, : 5);
    char p[3];
    float u;
    float v;
};

void UvAnim_Update(void *anim, Addr keys)
{
    char *key = (char *)KeyAnim_Advance((KeyAnim *)((UvAnim *)anim), (void *)keys, 0x10, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)((UvAnim *)anim), (void *)keys, 0x10);
    if (ratio == 0.0f)
        return;
    Vfpu_Vec2Lerp((Vec3 *)(&((UvAnim *)anim)->u), key + 8, key + 0x18, ratio);
    ((UvAnim *)anim)->active = ((UvAnim *)anim)->u != 0.0f || ((UvAnim *)anim)->v != 0.0f;
}
