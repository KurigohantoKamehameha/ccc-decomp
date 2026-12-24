#include "game/game_camera.h"

extern "C" void GameCamera_HaltShake(GameCamera *s)
{
    if (s->shakeFrame != -1 && s->shakeMode != 4) {
        s->eye = s->shakeEye;
        s->target = s->shakeTarget;
    }
    unsigned int flags = s->flags;
    s->shakeFrame = -1;
    s->shakeFrames = -1;
    ((volatile GameCamera *)s)->shakeForever = 0;
    s->flags = flags | 0x20;
}
