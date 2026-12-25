#include "game/uv_anim_data.h"
#include "game/anim_timing.h"
#include "game/file_buffer_funcs.h"
#include "game/file_buffer_globals.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/math_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

struct C {
    char pad[0x18];
    void *vt;
    AnimTiming *data;
};

void *UvAnimData_Ctor(void *anim)
{
    C *c = (C *)anim;
    FileBuffer_Ctor((FileBuffer *)c);
    c->data = 0;
    return c;
}

void UvAnimData_Dtor(UvAnimData *uvAnimData, int flag)
{
    if (uvAnimData) {
        uvAnimData->vtable = FileBuffer_vtable;
        UvAnimData_Release(uvAnimData);
        FileBuffer_Dtor((FileBuffer *)uvAnimData, 0);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), uvAnimData);
    }
}

void UvAnimData_Release(UvAnimData *uvAnimData)
{
    if (((AnimTiming *)uvAnimData->data)) {
        File_Free((void *)(int)((AnimTiming *)uvAnimData->data));
        uvAnimData->data = (void *)0;
    }
}

void UvAnimData_LoadFile(UvAnimData *uvAnimData, char *src)
{
    uvAnimData->data = (void *)(File_Load(src, 0, 0, -1, 0, 0));
    UvAnimData_Relocate(uvAnimData);
}

void UvAnimData_LoadFileMode4(UvAnimData *uvAnimData, char *src)
{
    uvAnimData->data = (void *)(File_Load(src, 4, 0, -1, 0, 0));
    UvAnimData_Relocate(uvAnimData);
}

float UvAnimData_GetLength(UvAnimData *uvAnimData)
{
    AnimTiming *animTiming = ((AnimTiming *)uvAnimData->data);
    if (!animTiming)
        return 0.0f;
    return (animTiming->frameCount - 1.0f) * animTiming->frameTime;
}

typedef struct Key {
    int t;
    int pad[3];
} Key;

typedef struct Track {
    char pad[0x40];
    int id;
    int n;
    Key *keys;
} Track;

typedef struct Anim {
    int pad;
    float rate;
    int n;
    Track *tracks;
} Anim;

void UvAnimData_FindKeys(UvAnimData *uvAnimData, int id, void *prev, void *next, float time)
{
    Anim *anim = (Anim *)uvAnimData->data;
    Track *track = 0;
    float rate = anim->rate;
    Key *key;
    int i;
    for (i = 0; i < anim->n; i++) {
        if (anim->tracks[i].id == id) {
            track = &anim->tracks[i];
            break;
        }
    }
    if (track == 0)
        return;
    key = track->keys;
    for (i = 0; i < track->n; i++, key++) {
        if (!(rate * key->t < time)) {
            if (i != 0) {
                *((Key **)prev) = key - 1;
                *((Key **)next) = key;
            } else {
                *((Key **)next) = key;
                *((Key **)prev) = key;
            }
            return;
        }
    }
}

typedef struct GetMatrixKey {
    int frame;
    float x, y, rot;
} GetMatrixKey;

typedef struct GetMatrixTrack {
    int f0;
    float step;
} GetMatrixTrack;

typedef struct Mat {
    float m[12];
    float x, y, z, w;
} Mat;

typedef struct Mat2 {
    float m[4];
} Mat2;

extern "C" {
int UvAnimData_GetMatrix(UvAnimData *uvAnimData, int id, Mat *out, float time)
{
    GetMatrixTrack *track = (GetMatrixTrack *)uvAnimData->data;
    if (!track)
        return 0;
    {
        float z = 0.0f;
        float step = track->step;
        Vec4 p;
        float rot = z;
        GetMatrixKey *key = 0;
        GetMatrixKey *nextKey = 0;
        UvAnimData_FindKeys(uvAnimData, id, &key, &nextKey, time);
        Vfpu_Mat4Identity(out);
        if (!key || !nextKey)
            return 0;
        {
            Mat2 rotMat;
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
            Vfpu_Mat2Identity(&rotMat);
            sceVfpuMatrix2RotZ(&rotMat, &rotMat, rot);
            s.x = p.x;
            s.y = p.y;
            Vfpu_Mat2TransformVec2(&d, &rotMat, &s);
            out->x = d.x;
            out->y = d.y;
            return 1;
        }
    }
    return 0;
}
}

typedef struct Ent {
    char pad[0x48];
    int off;
} Ent;

void UvAnimData_Relocate(UvAnimData *uvAnimData)
{
    if (!(((AnimTiming *)uvAnimData->data)->flags & 1)) {
        Ent *entry;
        int i;
        int p = 0;
        if (((AnimTiming *)uvAnimData->data)->tracks)
            p = (int)((AnimTiming *)uvAnimData->data)->tracks + (int)&((AnimTiming *)uvAnimData->data)->tracks;
        ((AnimTiming *)uvAnimData->data)->tracks = (void *)p;
        entry = (Ent *)((AnimTiming *)uvAnimData->data)->tracks;
        for (i = 0; i < ((AnimTiming *)uvAnimData->data)->trackCount; i++) {
            int q = 0;
            if (entry[i].off)
                q = entry[i].off + (int)&entry[i].off;
            entry[i].off = q;
        }
        ((AnimTiming *)uvAnimData->data)->flags |= 1;
    }
}
