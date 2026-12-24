extern "C" {
extern unsigned char g_MinimapLoaded;
extern char g_EnemyFlags[1];

typedef struct E {
    char p[0x2C];
    unsigned char b;
} E;

extern void MinimapFlags_Add(void *, int, unsigned char);
extern E *Minimap_FindEnemyFlag(int, int);

void Minimap_SetEnemyFlag(int a, int b, unsigned char v)
{
    E *e;
    if (!g_MinimapLoaded) {
        MinimapFlags_Add(g_EnemyFlags, b, v);
    } else {
        e = Minimap_FindEnemyFlag(a, b);
        if (e)
            e->b = v;
    }
}
}
