#include "game/model.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

void Model_Reset(Model *model)
{
    model->data = 0;
    model->motion = 0;
    model->scale = 1.0f;
    model->position.x = 0.0f;
    model->position.y = 0.0f;
    model->position.z = 0.0f;
    ((float *)model)[7] = 1.0f;
    model->rotation.x = 0.0f;
    model->rotation.y = 0.0f;
    model->rotation.z = 0.0f;
    ((float *)model)[11] = 1.0f;
    model->skinMatrices = 0;
    model->boneMatrices = 0;
    model->textures = 0;
    model->alpha = 0xff;
    model->loop = 1;
    model->tagged8 = 0;
    model->blendStep = 0.25f;
    model->blend = 1.0f;
    model->nextMotion = 0;
    model->frame = 0.0f;
    model->speed = 2.0f;
    model->rangeStart = -1.0f;
    model->rangeEnd = -1.0f;
    model->speedScale = 1.0f;
    model->uvTime = 0.0f;
    model->uvSpeed = 2.0f;
    model->uvSpeedScale = 1.0f;
    model->uvAnim = 0;
    model->colorTime = 0.0f;
    model->colorSpeed = 2.0f;
    model->colorSpeedScale = 1.0f;
    model->colorAnim = 0;
    model->motionCount = 0;
    model->materialTime = 0.0f;
    model->materialSpeed = 2.0f;
    model->materialSpeedScale = 1.0f;
    model->materialAnim = 0;
    model->motionPaused = 0;
    model->uvPaused = 0;
    model->colorPaused = 0;
    model->materialPaused = 0;
    model->blendTime = 0.0f;
    model->nextFrame = 0.0f;
    model->flags = 0;
    model->rootMode = -1;
    model->rootScaleX = 1.0f;
    model->rootScaleY = 1.0f;
    model->rootScaleZ = 1.0f;
    model->color = -0x646465;
    model->rotations = 0;
    model->f1E8 = 0;
    model->shapeMotion = 0;
    model->boneListener = 0;
    model->baseModel = 0;
    model->useBoneOffsets = 0;
    model->bones = 0;
    model->boneBuffer = 0;
    model->parts = 0;
    model->partBuffer = 0;
    model->materials = 0;
    model->materialBuffer = 0;
    model->fogNear = 0.0f;
    model->fogFar = 0.0f;
    model->fogColor = 0;
    model->useTaggedHeap = 0;
    Vfpu_Mat4Identity(&model->matrix);
    return;
}
