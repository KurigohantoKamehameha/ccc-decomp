#include "game/enemy_flag.h"

extern "C" {

typedef struct EnemyFlag EnemyFlag;

extern void MinimapFlags_Add(struct EnemyFlag *q, int v, unsigned char b)
{
    for (int i = 0; i < 16; i++, q++) {
        if (!q->used) {
            q->id = v;
            q->value = b;
            q->used = 1;
            do {
            } while (0);
            return;
        }
    }
}
}
