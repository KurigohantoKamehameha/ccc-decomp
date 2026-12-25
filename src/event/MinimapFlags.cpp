#include "game/enemy_flag.h"
#include "game/mem_funcs.h"
#include "game/minimap_flags_funcs.h"

void *MinimapFlags_Ctor(void *p)
{
    MinimapFlags_Clear((EnemyFlag *)p);
    return p;
}

void MinimapFlags_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void MinimapFlags_Clear(EnemyFlag *enemyFlag)
{
    for (int i = 0; i < 16; i++, enemyFlag++) {
        enemyFlag->id = -1;
        enemyFlag->value = 0;
        enemyFlag->used = 0;
    }
}

extern void MinimapFlags_Add(EnemyFlag *enemyFlag, int v, unsigned char b)
{
    for (int i = 0; i < 16; i++, enemyFlag++) {
        if (!enemyFlag->used) {
            enemyFlag->id = v;
            enemyFlag->value = b;
            enemyFlag->used = 1;
            do {
            } while (0);
            return;
        }
    }
}

extern void MinimapFlags_Remove(EnemyFlag *enemyFlag, int v)
{
    for (int i = 0; i < 16; i++, enemyFlag++) {
        if ((!enemyFlag->used) && (enemyFlag->id == v)) {
            do {
            } while (0);
            enemyFlag->value = 0;
            enemyFlag->used = 0;
            do {
                return;
            } while (0);
        }
    }
}

bool MinimapFlags_Get(EnemyFlag *enemyFlag, int id, unsigned char *out)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (enemyFlag[i].used == 1 && enemyFlag[i].id == id) {
            *out = enemyFlag[i].value;
            return 1;
        }
    }
    return 0;
}
