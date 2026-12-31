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
extern "C" bool Motion_GetKeyTransform(Motion *, int, float, Vec3 *, Vec4 *, Vec3 *, Bone *);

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

struct R5 { short x, y, z, w; unsigned short time; };
struct P4 { float x, y, z; int time; };
struct S4 { short x, y, z; unsigned short time; };
#define K (1.0f / 4096.0f)

extern "C" bool Motion_GetKeyTransform(Motion *motion, int id, float time, Vec3 *position, Vec4 *rotation, Vec3 *scale, Bone *bone)
{
    if (!motion->data)
        return false;
    if (motion->data->flags & 2) {
        id = Motion_FindPart(motion, bone->id);
        if (id == -1)
            return false;
    }
    if (id >= motion->data->partCount)
        return false;
    Track *track = &motion->data->parts[id].track;
    REF(void) times;
    if (rotation) {
        R5 *keys = (R5 *)track->rotations;
        if (!keys)
            return false;
        if (track->rotationCount >= 2) {
            int found = -1;
            times = (void *)track->rotations;
            int now = (int)time;
            int i = 0;
            { R5 *q = (R5 *)times; for (; i < track->rotationCount - 1; i++) if (q[i].time <= now && now < q[i + 1].time) { found = i; break; } }
            if (found < 0)
                found = track->rotationCount - 1;
            bool end = found == track->rotationCount - 1;
            if (end == true)
                found = track->rotationCount - 1;
            bool single = track->rotationCount == 1;
            if (single == true)
                found = 0;
            R5 *key = &keys[found];
            if (single == true || end == true) {
                rotation->x = key->x * K; rotation->y = key->y * K; rotation->z = key->z * K; rotation->w = key->w * K;
            } else {
                Vec4 a, b;
                times = &((R5 *)times)[found];
                float start = ((R5 *)times)[0].time;
                float span = fabs(((R5 *)times)[1].time - start);
                float weight = (time - start) * (1.0f / span);
                a.x = key[0].x * K; a.y = key[0].y * K; a.z = key[0].z * K; a.w = key[0].w * K;
                b.x = key[1].x * K; b.y = key[1].y * K; b.z = key[1].z * K; b.w = key[1].w * K;
                Quat_Slerp(rotation, &a, &b, weight);
            }
        } else {
            rotation->x = keys->x * K; rotation->y = keys->y * K; rotation->z = keys->z * K; rotation->w = keys->w * K;
        }
    }
    if (position) {
        P4 *keys = (P4 *)track->positions;
        if (!keys)
            return false;
        if (track->positionCount >= 2) {
            times = (void *)track->positions;
            int now = (int)time;
            int found = -1;
            int i = 0;
            { P4 *q = (P4 *)times; for (; i < track->positionCount - 1; i++) if (q[i].time <= now && now < q[i + 1].time) { found = i; break; } }
            if (found < 0)
                found = track->positionCount - 1;
            bool end = found == track->positionCount - 1;
            if (end == true)
                found = track->positionCount - 1;
            bool single = track->positionCount == 1;
            if (single == true)
                found = 0;
            if (single == true || end == true) {
                position->x = keys[found].x; position->y = keys[found].y; position->z = keys[found].z;
            } else {
                times = &((P4 *)times)[found];
                float start = ((P4 *)times)[0].time;
                float span = fabs(((P4 *)times)[1].time - start);
                float weight = (time - start) * (1.0f / span);
                LerpVec3(position, (Vec3 *)&keys[found], (Vec3 *)&keys[found + 1], weight);
            }
        } else {
            position->x = keys->x; position->y = keys->y; position->z = keys->z;
        }
    }
    if (scale) {
        S4 *keys = (S4 *)track->scales;
        if (!keys) {
            scale->x = bone->scale.x; scale->y = bone->scale.y; scale->z = bone->scale.z;
        } else if (track->scaleCount >= 2) {
            times = (void *)track->positions;
            int now = (int)time;
            int found = -1;
            int i = 0;
            { S4 *q = (S4 *)times; for (; i < track->scaleCount - 1; i++) if (q[i].time <= now && now < q[i + 1].time) { found = i; break; } }
            if (found < 0)
                found = track->scaleCount - 1;
            bool end = found == track->scaleCount - 1;
            if (end == true)
                found = track->scaleCount - 1;
            bool single = track->scaleCount == 1;
            if (single == true)
                found = 0;
            S4 *key = &keys[found];
            if (single == true || end == true) {
                scale->x = key->x * K; scale->y = key->y * K; scale->z = key->z * K;
            } else {
                Vec3 a, b;
                times = &((S4 *)times)[found];
                float start = ((S4 *)times)[0].time;
                float span = fabs(((S4 *)times)[1].time - start);
                float weight = (time - start) * (1.0f / span);
                a.x = key[0].x * K; a.y = key[0].y * K; a.z = key[0].z * K;
                b.x = key[1].x * K; b.y = key[1].y * K; b.z = key[1].z * K;
                Vfpu_Vec3Lerp(scale, &a, &b, weight);
            }
        } else {
            scale->x = keys->x * K; scale->y = keys->y * K; scale->z = keys->z * K;
        }
    }
    return true;
}
