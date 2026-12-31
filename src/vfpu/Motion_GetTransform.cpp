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
extern "C" bool Motion_GetKeyTransform(Motion *, int, float, Vec3 *, Vec4 *, Vec3 *, Bone *);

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

static inline int RotIndex(const Track *t, int frame) { return frame < t->rotationCount - 1 ? frame : frame - 1; }
static inline int PosIndex(const Track *t, int frame) { return frame < t->positionCount - 1 ? frame : frame - 1; }
static inline int ScaIndex(const Track *t, int frame) { return frame < t->scaleCount - 1 ? frame : frame - 1; }

extern "C" bool Motion_GetTransform(Motion *motion, int id, float time, Vec3 *position, Vec4 *rotation, Vec3 *scale, Bone *bone)
{
    if (!motion->data)
        return 0;
    MotionData *data = motion->data;
    float step = data->step;
    if (data->flags & 4)
        return Motion_GetKeyTransform(motion, id, time, position, rotation, scale, bone);
    if (motion->data->flags & 1)
        return Motion_GetPackedTransform(motion, id, time, position, rotation, scale, bone);
    if (motion->data->flags & 2) {
        id = Motion_FindPart(motion, bone->id);
        if (id == -1)
            return 0;
    }
    int shift;
    if (step == 1.0f) shift = 0; else if (step == 2.0f) shift = 1; else shift = 2;
    int frame;
    float last = (float)(((int)motion->data->last >> shift) << shift);
    if (last < time) {
        frame = (int)(last / step);
        frame += (int)(time - last);
        if (frame < motion->data->frames)
            time = time - ((time - last) + last);
        else
            time = 1.0f;
    } else {
float at = time / step; frame = TruncateToInt(at); time = fabs(at - (float)TruncateToInt(at));
    }
    MotionPart *part = &motion->data->parts[id];
    if (rotation) {
        Vec4 *keys = 0; Track *track = &part->track; keys = (Vec4 *)track->rotations;
        if (track->rotationCount != 1) {
            Vec4 *key = &keys[RotIndex(track, frame)];
            Vec4 a, b;
            a.x = key[0].x; a.y = key[0].y; a.z = key[0].z; a.w = key[0].w;
            b.x = key[1].x; b.y = key[1].y; b.z = key[1].z; b.w = key[1].w;
            Quat_Slerp(rotation, &a, &b, time);
        } else {
            rotation->x = bone->rotation.x; rotation->y = bone->rotation.y; rotation->z = bone->rotation.z; rotation->w = bone->rotation.w; }
    }
    if (position) {
        Vec3 *keys = 0; Track *track = &part->track; keys = (Vec3 *)track->positions;
        if (track->positionCount != 1) {
            int index = PosIndex(track, frame);
            LerpVec3(position, &keys[index], &keys[index + 1], time);
        } else
            { position->x = bone->position.x; position->y = bone->position.y; position->z = bone->position.z; }
    }
    if (scale) {
        Track *track = &part->track;
        Vec3 *keys = (Vec3 *)track->scales;
        if (!keys) {
            scale->x = 1.0f; scale->y = 1.0f; scale->z = 1.0f;
        } else if (track->scaleCount != 1) {
int index = ScaIndex(track, frame); __asm__ volatile (""); Vfpu_Vec3Lerp(scale, &keys[index], &keys[index + 1], time);
        } else
            { scale->x = bone->scale.x; scale->y = bone->scale.y; scale->z = bone->scale.z; }
    }
    return 1;
}
