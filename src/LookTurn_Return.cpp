#include "game/actor_motion.h"
#include "game/look_turn_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void LookTurn_Return(MotionAxis *axis)
{
    float temp_f13;
    float temp_f13_2;
    float temp_f13_3;

    temp_f13 = axis->current;
    if (temp_f13 < 0.0f) {
        temp_f13_2 = temp_f13 + 5.0f;
        axis->current = temp_f13_2;
        if (!(temp_f13_2 <= 0.0f)) {
            axis->current = 0.0f;
        }
    } else if (!(temp_f13 <= 0.0f)) {
        temp_f13_3 = temp_f13 - 5.0f;
        axis->current = temp_f13_3;
        if (temp_f13_3 < 0.0f) {
            axis->current = 0.0f;
        }
    }
}

#ifdef __cplusplus
}
#endif
