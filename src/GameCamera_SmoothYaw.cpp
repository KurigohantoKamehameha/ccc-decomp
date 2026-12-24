#include "game/save.h"
#include "game/game_camera.h"
#include "game/game_flags.h"
#include "game/event_funcs.h"
#include "game/game_camera_funcs.h"

extern "C" {
extern float Camera_GetYaw(void *);
extern float Angle_AbsDiffRad(float, float);

void GameCamera_SmoothYaw(GameCamera *motion)
{
    if (Event_IsActive() || !(g_GameState.flags & GAME_FIELD_ACTIVE))
        return;
    switch (motion->mode) {
    case 3:
    case 5:
    case 6:
    case 9:
    case 15: {
        float target = Camera_GetYaw(((char *)&motion->camera));
        if (motion->flags & 0x40) {
            motion->smoothYaw = motion->smoothYawGoal = Camera_GetYaw(((char *)&motion->camera));
            motion->flags &= ~0x40u;
        }
        if (motion->smoothFrame < 30) {
            float current = motion->smoothYaw;
            float delta = Angle_AbsDiffRad(target, current);
            motion->smoothYaw = motion->smoothYawGoal = current + delta * 0.05f;
            if (++motion->smoothFrame == 30) {
                motion->smoothYaw = motion->smoothYawGoal = target;
            }
        } else {
            motion->smoothYaw = motion->smoothYawGoal = target;
        }
        break;
    }
    }
}
}
