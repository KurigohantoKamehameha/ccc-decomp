#include "game/minimap_flags_funcs.h"
#include "game/minimap_funcs.h"

extern "C" {
extern unsigned char g_MinimapLoaded;
extern char g_EnemyFlags[1];

typedef struct E {
    char p[0x2C];
    unsigned char b;
} E;

void Minimap_SetEnemyFlag(int a, int b, unsigned char v)
{
    E *e;
    if (!g_MinimapLoaded) {
        MinimapFlags_Add((EnemyFlag *)g_EnemyFlags, b, v);
    } else {
        e = (E *)Minimap_FindEnemyFlag((MinimapMarks *)a, b);
        if (e)
            e->b = v;
    }
}
}
