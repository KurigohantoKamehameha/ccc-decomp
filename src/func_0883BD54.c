#include "game/funcs.h"
#include "game/protos.h"
#include "game/bone_model.h"

void func_0883BD54(Mat4 *out, BoneModel *model)
{
    BoneTransform transform;
    Vec4 position;
    Mat4 original;

    func_0883BB84(&original, model);
    transform.matrix = original;
    position = transform.parts.position;
    Vfpu_Mat4Identity(&transform.matrix);
    transform.parts.position = position;
    *out = transform.matrix;
}
