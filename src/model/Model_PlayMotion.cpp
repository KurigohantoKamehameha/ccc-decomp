#include "game/model.h"
#include "game/motion.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"

struct MotionListener {
    virtual void OnMotion(Model *, Motion *, int, int);
};

void Model_PlayMotion(Model *model, int kind, int key, unsigned char loop, unsigned char fade, float time)
{
    Motion *motion = 0;
    model->loop = loop;
    int idx = -1;
    if (kind == 0) {
        if (key < 0 || key >= 32)
            return;
        motion = (Motion *)model->motions[key];
        idx = key;
    } else if (kind == 1) {
        for (int i = 0; i < model->motionCount; i++) {
            Motion *motions = (Motion *)model->motions[i];
            if (motions && motions->id == key) {
                motion = motions;
                idx = i;
                break;
            }
        }
    }
    if (motion) {
        if (fade == 1 && model->motion && model->nextMotion != model->motion && model->motion != motion) {
            model->nextMotion = model->motion;
            if (model->flags & 1) {
                model->blendTime = model->frame;
                if (model->blendTime > Motion_GetLength((Motion *)model->nextMotion))
                    model->blendTime = Motion_GetLength((Motion *)model->nextMotion);
                model->nextFrame = 1.0f / model->blendStep;
                if (model->nextFrame > Motion_GetLength(motion))
                    model->nextFrame = Motion_GetLength(motion);
            } else {
                model->blendTime = model->frame;
                model->nextFrame = 0.0f;
            }
            model->blend = 0.0f;
            model->frame = 0.0f;
        } else {
            model->blend = 1.0f;
        }
        model->motion = motion;
        model->frame = time < 0.0f ? 0.0f : time;
    }
    model->rangeStart = -1.0f;
    model->rangeEnd = -1.0f;
    if (model->boneListener)
        ((MotionListener *)model->boneListener)->OnMotion(model, (Motion *)model->motion, kind, idx);
}
