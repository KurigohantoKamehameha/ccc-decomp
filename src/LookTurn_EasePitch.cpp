#include "game/actor_motion.h"
#include "game/angle_funcs.h"
#include "game/look_turn_funcs.h"

static inline int NextFrame(const int &current, const int &limit)
{
    int frame;
    if (current < limit) {
        frame = current + 1;
    } else {
        frame = limit;
    }
    return frame;
}

void LookTurn_EasePitch(MotionAxis *object, int mode, unsigned char enabled)
{
    if (enabled && object->elapsed < object->duration) {
        float sample = Angle_Diff(object->goal, object->origin);
        object->pitchDir = mode;
        if (mode == 1) {
            float bound = LookTurn_Ease(object);
            object->current = bound;
            if (sample <= object->current) {
                object->current = sample;
            }
        } else if (mode == 0) {
            float bound = LookTurn_Ease(object);
            object->current = bound;
            if (!(sample < object->current)) {
                object->current = sample;
            }
        }
        object->elapsed = NextFrame(object->elapsed, object->duration);
    }
}
