#include "game/ref.h"
#include "game/types.h"
#include "game/vfpu_funcs.h"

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

extern "C" void Model_UpdateAnims(ModelTransform *);
extern "C" void Model_UpdateTweens(ModelTransform *);

extern "C" void Model_Update(ModelTransform *model)
{
    if (!model->skeleton)
        return;

    Mat4 transform;
    Vfpu_Mat4Identity(&transform);
    Vfpu_Mat4Scale(&transform, &transform, model->scale);
    sceVfpuMatrix4Rot(&transform, &transform, &model->rotation);
    TranslateMatrix(&model->world, &transform, &model->position);
    Model_UpdateAnims(model);
    Model_UpdateTweens(model);
}
