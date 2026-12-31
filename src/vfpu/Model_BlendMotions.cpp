#include "game/ref.h"
#include "game/dispatch.h"
#include "game/types.h"
#include "game/libc_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

static inline void TranslateMatrix(Mat4 *out, Mat4 *matrix, Vec4 *position)
{
    _asm {
        lv.q C000, 0(matrix)
        lv.q C010, 16(matrix)
        lv.q C020, 32(matrix)
        lv.q C030, 48(matrix)
    }
    _asm {
        lv.q C100, 0(position)
        vadd.t C100, C100, C030
        sv.q C000, 0(out)
        sv.q C010, 16(out)
        sv.q C020, 32(out)
        sv.q C100, 48(out)
    }
}

static inline void MultiplyAttachment(Mat4 *out, const Mat4 *local, const Mat4 *world)
{
    _asm {
        lv.q C100, 0(world)
        lv.q C110, 16(world)
        lv.q C120, 32(world)
        lv.q C130, 48(world)
    }
    _asm {
        lv.q C200, 0(local)
        lv.q C210, 16(local)
        lv.q C220, 32(local)
        lv.q C230, 48(local)
        vmmul.q E000, E200, E100
    }
    _asm {
        sv.q C000, 0(out)
        sv.q C010, 16(out)
        sv.q C020, 32(out)
        sv.q C030, 48(out)
    }
}

static inline void QuaternionMatrix(Mat4 *out, const Vec4 *rotation)
{
    _asm {
        lv.q C130, 0(rotation)
        vmov.q C100, C130[w,z,-y,-x]
        vmov.q C110, C130[-z,w,x,-y]
        vmov.q C120, C130[y,-x,w,-z]
        vmov.q C200, C130[w,z,-y,x]
        vmov.q C210, C130[-z,w,x,y]
        vmov.q C220, C130[y,-x,w,z]
        vmov.q C230, C130[-x,-y,-z,w]
        vmmul.q E000, E200, E100
        vidt.q R003
        vidt.q C030
        sv.q C000, 0(out)
        sv.q C010, 16(out)
        sv.q C020, 32(out)
        sv.q C030, 48(out)
    }
}

struct AnimatedModel;

struct AnimatedBone {
    char pad00[0x20];
    Mat4 correction;
    Mat4 local;
    int parent;
    int fA4;
    REF(Vec3) pivot;
    Vec3 position;
    char padB8[8];
    Vec4 rotation;
    Vec3 scale;
    int flags;
    short id;
    char padE2[0xE];
};

struct AnimatedSkeleton {
    int count;
    REF(AnimatedBone) bones;
};

struct BoneListener {
    VTABLE
    VIRTUAL(1, void, Adjust, (AnimatedBone *bones, AnimatedBone *bone, Vec4 *position, Vec4 *rotation, Vec4 *scale, AnimatedModel *model), (void *, AnimatedBone *, AnimatedBone *, Vec4 *, Vec4 *, Vec4 *, AnimatedModel *), (self, bones, bone, position, rotation, scale, model));
};

struct ModelListener {
    VTABLE
    VIRTUAL(1, void, Updated, (AnimatedModel *model), (void *, AnimatedModel *), (self, model));
};

struct AnimatedModel {
    unsigned flags;
    REF(AnimatedSkeleton) skeleton;
    char pad08[0x78];
    REF(Motion) motion;
    REF(Motion) nextMotion;
    char pad88[0x84];
    float time;
    char pad110[0x10];
    float blend;
    char pad124[4];
    float nextTime;
    float blendTime;
    char pad130[8];
    REF(AnimatedModel) target;
    unsigned char attached;
    char pad13D[0x87];
    int rootMode;
    char pad1C8[8];
    Vec3 rootScale;
    char pad1DC[8];
    REF(BoneListener) boneListener;
    int f1E8;
    REF(ModelListener) modelListener;
};

extern "C" void sceVfpuQuaternionSlerp(void *, const void *, const void *, float);
extern "C" void Model_BlendMotions(AnimatedModel *);
extern "C" bool Motion_GetTransform(Motion *, int, float, Vec4 *, Vec4 *, Vec4 *, AnimatedBone *);

static inline void MultiplyMatrix(Mat4 *out, const Mat4 *matrix, const Mat4 *factor)
{
    _asm {
        lv.q C100, 0(matrix)
        lv.q C110, 16(matrix)
        lv.q C120, 32(matrix)
        lv.q C130, 48(matrix)
    }
    _asm {
        lv.q C200, 0(factor)
        lv.q C210, 16(factor)
        lv.q C220, 32(factor)
        lv.q C230, 48(factor)
        vmmul.q M000, M200, M100
    }
    _asm {
        sv.q C000, 0(out)
        sv.q C010, 16(out)
        sv.q C020, 32(out)
        sv.q C030, 48(out)
    }
}

extern int D_089BE558[3];
#define Abs(x) ((x) < 0.0f ? -(x) : (x))

extern "C" void Model_BlendMotions(AnimatedModel *model)
{
    if (!model->motion)
        return;
    unsigned first, second;
    Mat4 rotation;
    Vec4 quaternion __attribute__((aligned(16)));
    Vec4 position __attribute__((aligned(16)));
    Vec4 scale __attribute__((aligned(16)));
    Vec4 nextQuaternion __attribute__((aligned(16)));
    Vec4 nextPosition __attribute__((aligned(16)));
    Vec4 nextScale __attribute__((aligned(16)));
    position.w = 1.0f;
    nextPosition.w = 1.0f;
    first = -1;
    second = -1;
    if (model->rootMode != -1) {
        first = Model_FindBone((Model *)model, 2);
        second = Model_FindBone((Model *)model, 0xD);
    }
    AnimatedBone *bone = model->skeleton->bones;
    for (int i = 0; i < model->skeleton->count; ++i, ++bone) {
        AnimatedBone *other = (AnimatedBone *)Model_FindBaseBone((Model *)model, bone->id);
        if (Motion_GetTransform(model->motion, i, model->blendTime, &position, &quaternion, &scale, bone)) {
            bool ok = Motion_GetTransform(model->nextMotion, i, model->nextTime, &nextPosition, &nextQuaternion, &nextScale, bone);
            if (ok == true) {
                int id = Model_GetBoneId((Model *)model, i);
                bool found = false;
                for (unsigned j = 0; j < 3; j++) {
                    if (id == D_089BE558[j]) {
                        found = true;
                        break;
                    }
                }
                if (found == true) {
                    float positionX = Abs(position.x);
                    float positionY = Abs(position.y);
                    float positionZ = Abs(position.z);
                    float quaternionX = Abs(quaternion.x);
                    float quaternionY = Abs(quaternion.y);
                    float quaternionZ = Abs(quaternion.z);
                    float quaternionW = Abs(quaternion.w);
                    float nextPositionX = Abs(nextPosition.x);
                    float nextPositionY = Abs(nextPosition.y);
                    float nextPositionZ = Abs(nextPosition.z);
                    float nextQuaternionX = Abs(nextQuaternion.x);
                    float nextQuaternionY = Abs(nextQuaternion.y);
                    float nextQuaternionZ = Abs(nextQuaternion.z);
                    float nextQuaternionW = Abs(nextQuaternion.w);
                    if ((nextPositionX > 0.0f || nextPositionY > 0.0f || nextPositionZ > 0.0f || nextQuaternionX > 0.0f || nextQuaternionY > 0.0f || nextQuaternionZ > 0.0f || nextQuaternionW > 1.0f) && positionX < 0.0001f && positionY < 0.0001f && positionZ < 0.0001f && quaternionX < 0.0001f && quaternionY < 0.0001f && quaternionZ < 0.0001f && quaternionW < 1.0001f) {
                        ok = false;
                        nextPosition.x = 0.0f;
                        nextPosition.y = 0.0f;
                        nextPosition.z = 0.0f;
                        nextPosition.w = 1.0f;
                        nextQuaternion.x = 0.0f;
                        nextQuaternion.y = 0.0f;
                        nextQuaternion.z = 0.0f;
                        nextQuaternion.w = 1.0f;
                        position.x = 0.0f;
                        position.y = 0.0f;
                        position.z = 0.0f;
                        position.w = 1.0f;
                        quaternion.x = 0.0f;
                        quaternion.y = 0.0f;
                        quaternion.z = 0.0f;
                        quaternion.w = 1.0f;
                    }
                }
            }
            if (ok == true) {
                sceVfpuQuaternionSlerp(&quaternion, &nextQuaternion, &quaternion, model->blend);
                Vfpu_Vec3Lerp((Vec3 *)&scale, (Vec3 *)&nextScale, (Vec3 *)&scale, model->blend);
                Vfpu_Vec3Lerp((Vec3 *)&position, (Vec3 *)&nextPosition, (Vec3 *)&position, model->blend);
                if (i == first || i == second) {
                    position.x *= model->rootScale.x;
                    position.y *= model->rootScale.y;
                    position.z *= model->rootScale.z;
                }
                if (model->boneListener)
                    model->boneListener->Adjust(model->skeleton->bones, bone, &position, &quaternion, &scale, model);
                Mat4 scaling;
                QuaternionMatrix(&rotation, &quaternion);
                Mat4_SetScale(scaling.m, scale.x, scale.y, scale.z);
                MultiplyAttachment(&rotation, &scaling, &rotation);
                TranslateMatrix(&bone->local, &rotation, &position);
                if (other)
                    TranslateMatrix(&other->local, &rotation, &position);
                if ((bone->flags & 2) && *(int *)bone->pivot != -1) {
                    Mat4 offset, temp;
                    Vfpu_Mat4Identity(&offset);
                    offset.m[12] = bone->pivot->x;
                    offset.m[13] = bone->pivot->y;
                    offset.m[14] = bone->pivot->z;
                    MultiplyMatrix(&temp, &bone->local, &offset);
                    offset.m[12] = -offset.m[12];
                    offset.m[13] = -offset.m[13];
                    offset.m[14] = -offset.m[14];
                    MultiplyMatrix(&bone->local, &offset, &temp);
                    if (other) {
                        Mat4 offset, temp;
                        Vfpu_Mat4Identity(&offset);
                        offset.m[12] = other->pivot->x;
                        offset.m[13] = other->pivot->y;
                        offset.m[14] = other->pivot->z;
                        MultiplyMatrix(&temp, &other->local, &offset);
                        offset.m[12] = -offset.m[12];
                        offset.m[13] = -offset.m[13];
                        offset.m[14] = -offset.m[14];
                        MultiplyMatrix(&other->local, &offset, &temp);
                    }
                }
            } else {
                if (model->boneListener)
                    model->boneListener->Adjust(model->skeleton->bones, bone, &position, &quaternion, &scale, model);
                Mat4 scaling;
                QuaternionMatrix(&rotation, &quaternion);
                Mat4_SetScale(scaling.m, scale.x, scale.y, scale.z);
                MultiplyAttachment(&rotation, &scaling, &rotation);
                if (i == first || i == second) {
                    position.x *= model->rootScale.x;
                    position.y *= model->rootScale.y;
                    position.z *= model->rootScale.z;
                }
                TranslateMatrix(&bone->local, &rotation, &position);
                if (other)
                    TranslateMatrix(&other->local, &rotation, &position);
                if ((bone->flags & 2) && *(int *)bone->pivot != -1) {
                    Mat4 offset, temp;
                    Vfpu_Mat4Identity(&offset);
                    offset.m[12] = bone->pivot->x;
                    offset.m[13] = bone->pivot->y;
                    offset.m[14] = bone->pivot->z;
                    MultiplyMatrix(&temp, &bone->local, &offset);
                    offset.m[12] = -offset.m[12];
                    offset.m[13] = -offset.m[13];
                    offset.m[14] = -offset.m[14];
                    MultiplyMatrix(&bone->local, &offset, &temp);
                    if (other) {
                        Mat4 offset, temp;
                        Vfpu_Mat4Identity(&offset);
                        offset.m[12] = other->pivot->x;
                        offset.m[13] = other->pivot->y;
                        offset.m[14] = other->pivot->z;
                        MultiplyMatrix(&temp, &other->local, &offset);
                        offset.m[12] = -offset.m[12];
                        offset.m[13] = -offset.m[13];
                        offset.m[14] = -offset.m[14];
                        MultiplyMatrix(&other->local, &offset, &temp);
                    }
                }
            }
        } else {
            Vec4 quaternion __attribute__((aligned(16)));
            Vec4 position __attribute__((aligned(16)));
            Vec4 scale __attribute__((aligned(16)));
            memcpy(&quaternion, &bone->rotation, sizeof(Vec4));
            memcpy(&position, &bone->position, sizeof(Vec3));
            memcpy(&scale, &bone->scale, sizeof(Vec3));
            position.w = 1.0f;
            scale.w = 1.0f;
            if (model->boneListener)
                model->boneListener->Adjust(model->skeleton->bones, bone, &position, &quaternion, &scale, model);
            Mat4 scaling;
            QuaternionMatrix(&rotation, &quaternion);
            Mat4_SetScale(scaling.m, scale.x, scale.y, scale.z);
            TranslateMatrix(&bone->local, &scaling, &position);
            MultiplyAttachment(&bone->local, &rotation, &bone->local);
        }
    }
}
