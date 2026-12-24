#include "game/model.h"

extern "C" {

void Model_AddMotion(Model *s, void *p)
{
    if (p) {
        for (int i = 0; i < s->motionCount; i++) {
            if (s->motions[i] == p)
                return;
        }
        for (int i = 0; i < 32; i++) {
            if (s->motions[i])
                continue;
            s->motions[i] = p;
            s->motionCount++;
            break;
        }
    }
}
}
