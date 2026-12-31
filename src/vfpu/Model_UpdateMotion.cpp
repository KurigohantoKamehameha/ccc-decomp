#include "game/ref.h"
#include "game/dispatch.h"
#include "game/types.h"
#include "game/libc_funcs.h"
#include "game/mat4_funcs.h"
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
struct Motion;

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

extern "C" int Model_FindBone(AnimatedModel *, int);
extern "C" AnimatedBone *Model_FindBaseBone(AnimatedModel *, int);
extern "C" void Model_AdvanceMotion(AnimatedModel *);
extern "C" void Model_UpdateBones(AnimatedModel *);
extern "C" void Model_UpdateOffsetBones(AnimatedModel *);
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

extern "C" void Model_UpdateMotion(AnimatedModel *model)
{
    if (!model->skeleton || !model->motion)
        return;
    model->flags &= ~0x20000;
    Model_AdvanceMotion(model);
    if (model->blend != 1.0f) {
        Model_BlendMotions(model);
    } else if (model->motion) {
        unsigned first = -1;
        int second = -1;
        if (model->rootMode != -1) {
            first = Model_FindBone(model, 2);
            second = Model_FindBone(model, 0xD);
        }
        Mat4 rotation;
        Vec4 quaternion __attribute__((aligned(16)));
        Vec4 position __attribute__((aligned(16)));
        Vec4 scale __attribute__((aligned(16)));
        AnimatedBone *bone = model->skeleton->bones;
        position.w = 1.0f;
        scale.w = 1.0f;
        for (int i = 0; i < model->skeleton->count; ++i, ++bone) {
            AnimatedBone *other = Model_FindBaseBone(model, bone->id);
            if (Motion_GetTransform(model->motion, i, model->time, &position, &quaternion, &scale, bone)) {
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
                    if (other)
                        MultiplyMatrix(&temp, &other->local, &offset);
                    offset.m[12] = -offset.m[12];
                    offset.m[13] = -offset.m[13];
                    offset.m[14] = -offset.m[14];
                    MultiplyMatrix(&bone->local, &offset, &temp);
                    if (other)
                        MultiplyMatrix(&other->local, &offset, &temp);
                }
            } else {
                Vec4 quaternion __attribute__((aligned(16)));
                Vec4 position __attribute__((aligned(16)));
                Vec4 scale __attribute__((aligned(16)));
                Mat4 scaling;
                memcpy(&quaternion, &bone->rotation, sizeof(Vec4));
                memcpy(&position, &bone->position, sizeof(Vec3));
                memcpy(&scale, &bone->scale, sizeof(Vec3));
                position.w = 1.0f;
                scale.w = 1.0f;
                if (model->boneListener)
                    model->boneListener->Adjust(model->skeleton->bones, bone, &position, &quaternion, &scale, model);
                QuaternionMatrix(&rotation, &quaternion);
                Mat4_SetScale(scaling.m, scale.x, scale.y, scale.z);
                TranslateMatrix(&bone->local, &scaling, &position);
                MultiplyAttachment(&bone->local, &rotation, &bone->local);
                if (other) {
                    TranslateMatrix(&other->local, &scaling, &position);
                    MultiplyAttachment(&other->local, &rotation, &other->local);
                }
            }
        }
    }
    if (model->attached == 1 && model->target)
        Model_UpdateOffsetBones(model);
    else
        Model_UpdateBones(model);
    if (model->modelListener)
        model->modelListener->Updated(model);
}
