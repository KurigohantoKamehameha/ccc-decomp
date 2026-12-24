#include "game/enemy_flag.h"

extern "C" {

typedef struct EnemyFlag EnemyFlag;

extern void MinimapFlags_Remove(struct EnemyFlag *q, int v)
{
    for (int i = 0; i < 16; i++, q++) {
        if ((!q->used) && (q->id == v)) {
            do {
            } while (0);
            q->value = 0;
            q->used = 0;
            do {
                return;
            } while (0);
        }
    }
}
}
