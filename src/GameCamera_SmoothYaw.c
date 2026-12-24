#include "game/save.h"
#include "game/game_camera.h"
extern unsigned char Event_IsActive(void);
extern float Camera_GetYaw(void *);
extern float Angle_AbsDiffRad(float, float);

void GameCamera_SmoothYaw(GameCamera *motion)
{
    if (Event_IsActive() || !(g_GameState.flags & 0x10)) return;
    switch (motion->f320) {
    case 3:
    case 5:
    case 6:
    case 9:
    case 15: {
        float target = Camera_GetYaw(((char *)&motion->camera));
        if (motion->flags & 0x40) {
            motion->f3B0 = motion->f3B4 = Camera_GetYaw(((char *)&motion->camera));
            motion->flags &= ~0x40u;
        }
        if (motion->f3B8 < 30) {
            float current = motion->f3B0;
            float delta = Angle_AbsDiffRad(target, current);
            motion->f3B0 = motion->f3B4 = current + delta * 0.05f;
            if (++motion->f3B8 == 30) {
                motion->f3B0 = motion->f3B4 = target;
            }
        } else {
            motion->f3B0 = motion->f3B4 = target;
        }
        break;
    }
    }
}
