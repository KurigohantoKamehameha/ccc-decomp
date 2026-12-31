#include "game/ref.h"
#include "game/addr.h"
#include "game/types.h"
#include "game/vfpu_funcs.h"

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

struct MaterialUpdate {
    int id;
    char pad04[8];
    unsigned char alpha;
    char pad0D[3];
};

struct ModelTransform {
    unsigned flags;
    REF(struct Skeleton) skeleton;
    char pad08[8];
    Vec4 position;
    Vec4 rotation;
    float scale;
    char pad34[0xC];
    Mat4 world;
    char pad80[0xB0];
    REF(Mat4) matrices;
    REF(Mat4) boneTransforms;
    char pad138[0xC];
    unsigned char alpha;
    char pad145[0xAF];
    REF(struct MatrixPatch) patches;
    int patchCount;
    REF(void) commands;
    unsigned commandBytes;
    char pad204[0xC];
    REF(struct MaterialUpdate) updates;
    REF(void) materialData;
    unsigned materialBytes;
};

extern "C" Mat4 *Model_GetBoneMatrix(ModelTransform *, Addr);

extern "C" void Model_GetBoneWorldMatrix(ModelTransform *model, int index, Mat4 *out)
{
    if (index == -1) {
        Vfpu_Mat4Identity(out);
        return;
    }

    const Mat4 *local = Model_GetBoneMatrix(model, index);
    MultiplyAttachment(out, local, &model->world);
}
