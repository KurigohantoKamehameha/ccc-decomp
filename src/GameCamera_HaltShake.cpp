#include "game/game_camera.h"

extern "C" void GameCamera_HaltShake(GameCamera *s)
{
    if (s->f500 != -1 && s->f510 != 4) {
        s->eye = s->f4E0;
        s->target = s->f4F0;
    }
    unsigned int flags = s->flags;
    s->f500 = -1;
    s->f504 = -1;
    ((volatile GameCamera *)s)->f524 = 0;
    s->flags = flags | 0x20;
}
