#include "game/save.h"
#include "game/hunting_funcs.h"
#include "game/hunting_hud_funcs.h"
#include "game/mem_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/hunting_hud_globals.h"

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct Hunt {
    char d[0x4C];

    Hunt() { HuntingHud_Ctor(this); }
};

extern "C" char D_089BBFF8[1];

struct V {
    float x, y, z, w;

    V(float a, float b, float c) : x(a), y(b), z(c) {}
};

static inline int Kind(void)
{
    int i, j;
    for (i = 0; i < sizeof(((int *)D_089BBFF0)) / sizeof(((int *)D_089BBFF0)[0]); i++)
        if (((int *)D_089BBFF0)[i] != -1 && ((int *)D_089BBFF0)[i] == g_GameState.area)
            return 1;
    for (j = 0; j < sizeof(((int *)D_089BBFF4)) / sizeof(((int *)D_089BBFF4)[0]); j++)
        if (((int *)D_089BBFF4)[j] != -1 && ((int *)D_089BBFF4)[j] == g_GameState.area)
            return 2;
    return 0;
}

void Hunting_LoadAssets(void)
{
    V v(240.0f, 136.0f, 0.0f);
    if (Kind())
        TexBank_Load(D_089BBFF8, 0x100, 0);
    g_HuntingHud = (HuntingHud *)(new Hunt);
    HuntingHud_Start((int)g_HuntingHud);
}
