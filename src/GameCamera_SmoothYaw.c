#include "game/save.h"

typedef struct {
    char pad00[0x48];
    unsigned int flags;
    char pad4C[4];
    char model[0x2D0];
    int mode;
    char pad324[0x8C];
    float current;
    float output;
    int frame;
} Motion;

extern unsigned char Event_IsActive(void);
extern float Camera_GetYaw(void *);
extern float Angle_AbsDiffRad(float, float);

void GameCamera_SmoothYaw(Motion *motion)
{
    if (Event_IsActive() || !(g_GameState.flags & 0x10)) return;
    switch (motion->mode) {
    case 3:
    case 5:
    case 6:
    case 9:
    case 15: {
        float target = Camera_GetYaw(motion->model);
        if (motion->flags & 0x40) {
            motion->current = motion->output = Camera_GetYaw(motion->model);
            motion->flags &= ~0x40u;
        }
        if (motion->frame < 30) {
            float current = motion->current;
            float delta = Angle_AbsDiffRad(target, current);
            motion->current = motion->output = current + delta * 0.05f;
            if (++motion->frame == 30) {
                motion->current = motion->output = target;
            }
        } else {
            motion->current = motion->output = target;
        }
        break;
    }
    }
}
