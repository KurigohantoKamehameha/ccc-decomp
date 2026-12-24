#include "game/model.h"
#include "game/model_funcs.h"

extern "C" {
void Model_AddMotion(Model *s, Motion *motion)
{
    if (motion) {
        for (int i = 0; i < s->motionCount; i++) {
            if (s->motions[i] == motion)
                return;
        }
        for (int i = 0; i < 32; i++) {
            if (s->motions[i])
                continue;
            s->motions[i] = motion;
            s->motionCount++;
            break;
        }
    }
}
}
