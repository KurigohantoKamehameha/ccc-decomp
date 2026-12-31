#include "game/ref.h"
#include "game/types.h"
#include "game/vfpu_funcs.h"

struct Attachment {
    Mat4 transforms[2];
    char pad80[0x100];
    int index;
    unsigned char mode;
};

struct Model {
    char pad00[0x8CC];
    REF(Attachment) attachment;
};

extern "C" void Actor_GetWorldMatrix(Mat4 *, Model *);
extern "C" int Actor_GetBoneMatrix(Model *, int, Mat4 *);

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

extern "C" void Actor_GetBodyMatrix(Mat4 *out, Model *model)
{
    Mat4 result;
    Vfpu_Mat4Identity(&result);
    if (!model->attachment) {
        *out = result;
        return;
    }
    if (model->attachment->mode == 1) {
        if (model->attachment->index >= 0) {
            Mat4 world, local, parent;
            Mat4 transform = model->attachment->transforms[1];
            local = transform;
            struct {
                Mat4 current;
                char pad40[0x40];
            } pose;
            Actor_GetWorldMatrix(&pose.current, model);
            world = pose.current;
            const Mat4 &worldMatrix = world;
            parent = worldMatrix;
            MultiplyAttachment(&result, &local, &parent);
        } else {
            Actor_GetBoneMatrix(model, 2, &result);
        }
    }
    *out = result;
}
