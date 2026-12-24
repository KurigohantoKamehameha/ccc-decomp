#include "game/enemy_flag.h"

extern "C" void MinimapFlags_Clear(struct EnemyFlag *q)
{
    for (int i = 0; i < 16; i++, q++) {
        q->id = -1;
        q->value = 0;
        q->used = 0;
    }
}
