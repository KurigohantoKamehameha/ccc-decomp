#include "game/ref.h"
#include "game/types.h"

struct Bone {
    char pad00[0x20];
    Mat4 correction;
    Mat4 local;
    int parent;
    char padA4[8];
    Vec3 position;
    char padB8[8];
    Vec4 rotation;
    Vec3 scale;
    char padDC[4];
    short id;
    char padE2[0xE];
};

struct Track {
    int frames;
    int positionCount;
    int rotationCount;
    int scaleCount;
    REF(void) positions;
    REF(void) rotations;
    REF(void) scales;
    int f1C;
};

struct MotionPart {
    char pad00[0x28];
    short id;
    char pad2A[6];
    Track track;
};

struct MotionData {
    int frames;
    int partCount;
    float step;
    REF(MotionPart) parts;
    int flags;
    float last;
};

struct Motion {
    REF(MotionData) data;
};

extern "C" double fabs(double);
extern "C" int Motion_FindPart(Motion *, int);
extern "C" void Quat_Slerp(Vec4 *, const Vec4 *, const Vec4 *, float);
extern "C" void *Vfpu_Vec3Lerp(void *, const void *, const void *, float);
extern "C" bool Motion_GetPackedTransform(Motion *, int, float, Vec3 *, Vec4 *, Vec3 *, Bone *);

static inline int TruncateToInt(float value)
{
    int result;
    float bits;
    __asm__ volatile ("trunc.w.s %1, %2\nmfc1 %0, %1" : "=r"(result), "=f"(bits) : "f"(value));
    return result;
}

static inline void LerpVec3(Vec3 *out, const Vec3 *start, const Vec3 *end, float weight)
{
    _asm {
        mfc1 $8, weight
        mtv $8, S030
        lv.s S010, 0(start)
        lv.s S011, 4(start)
        lv.s S012, 8(start)
        lv.s S020, 0(end)
        lv.s S021, 4(end)
        lv.s S022, 8(end)
        vsub.t C000, C020, C010
        vscl.t C000, C000, S030
        vadd.t C000, C010, C000
        sv.s S000, 0(out)
        sv.s S001, 4(out)
        sv.s S002, 8(out)
    }
}

struct Q4 { short x, y, z, w; };
struct Q3 { short x, y, z; };
#define K (1.0f / 4096.0f)

extern "C" bool Motion_GetPackedTransform(Motion *motion, int id, float time, Vec3 *position, Vec4 *rotation, Vec3 *scale, Bone *bone)
{
    if (!motion->data)
        return false;
    MotionData *data = motion->data;
    float step = data->step;
    if (data->flags & 2) {
        id = Motion_FindPart(motion, bone->id);
        if (id == -1)
            return false;
    }
    if (id >= motion->data->partCount)
        return false;
    MotionPart *part = &motion->data->parts[id];
    if (!part)
        return false;
    if (*(int *)((char *)part + 0x24) <= 0)
        return false;
    Track *track = &part->track;
    int shift;
    if (step == 1.0f) shift = 0; else if (step == 2.0f) shift = 1; else shift = 2;
    int frame;
    float last = (float)((TruncateToInt(motion->data->last) >> shift) << shift);
    if (last < time) {
        frame = TruncateToInt((last / step));
        frame += TruncateToInt((time - last));
        if (frame < motion->data->frames)
            time = time - ((time - last) + last);
        else
            time = 1.0f;
    } else {
        float at = time / step; frame = TruncateToInt(at); time = fabs(at - (float)TruncateToInt(at));
    }
    if (rotation) {
        Q4 *keys = (Q4 *)track->rotations;
        if (track->rotationCount != 1 && keys) {
            int end = track->rotationCount - 1;
            if (frame >= end) {
                Q4 *key = &keys[end];
                rotation->x = key->x * K; rotation->y = key->y * K; rotation->z = key->z * K; rotation->w = key->w * K;
            } else {
                Vec4 a, b;
                Q4 *key = &keys[frame];
                a.x = key[0].x * K; a.y = key[0].y * K; a.z = key[0].z * K; a.w = key[0].w * K;
                b.x = key[1].x * K; b.y = key[1].y * K; b.z = key[1].z * K; b.w = key[1].w * K;
                Quat_Slerp(rotation, &a, &b, time);
            }
        } else if (track->rotationCount == 1) {
            rotation->x = keys->x * K; rotation->y = keys->y * K; rotation->z = keys->z * K; rotation->w = keys->w * K;
        } else {
            rotation->x = bone->rotation.x; rotation->y = bone->rotation.y; rotation->z = bone->rotation.z; rotation->w = bone->rotation.w; }
    }
    if (position) {
        Vec3 *keys = (Vec3 *)track->positions;
        if (track->positionCount != 1 && keys) {
            int end = track->positionCount - 1;
            if (frame >= end) {
                Vec3 *key = &keys[end];
                position->x = key->x; position->y = key->y; position->z = key->z;
            } else
                LerpVec3(position, &keys[frame], &keys[frame + 1], time);
        } else if (track->positionCount == 1) {
            position->x = keys->x; position->y = keys->y; position->z = keys->z;
        } else
            { position->x = bone->position.x; position->y = bone->position.y; position->z = bone->position.z; }
    }
    if (scale) {
        Q3 *keys = (Q3 *)track->scales;
        if (!keys) {
            scale->x = 1.0f; scale->y = 1.0f; scale->z = 1.0f;
        } else if (track->scaleCount != 1) {
            int end = track->scaleCount - 1;
            if (frame >= end) {
                Q3 *key = &keys[end];
                scale->x = key->x * K; scale->y = key->y * K; scale->z = key->z * K;
            } else {
                Vec3 a, b;
                Q3 *key = &keys[frame];
                a.x = key[0].x * K; a.y = key[0].y * K; a.z = key[0].z * K;
                b.x = key[1].x * K; b.y = key[1].y * K; b.z = key[1].z * K;
                Vfpu_Vec3Lerp(scale, &a, &b, time);
            }
        } else if (track->scaleCount == 1) {
            scale->x = keys->x * K; scale->y = keys->y * K; scale->z = keys->z * K;
        } else
            { scale->x = bone->scale.x; scale->y = bone->scale.y; scale->z = bone->scale.z; }
    }
    return true;
}
