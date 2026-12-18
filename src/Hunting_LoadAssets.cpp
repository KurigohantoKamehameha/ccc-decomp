#include "game/save.h"
extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
extern "C" void *func_088C4150(void *);
struct Hunt { char d[0x4C]; Hunt() { func_088C4150(this); } };
extern "C" int func_088C41E8(void *);
extern "C" int TexBank_Load(char *, int, int);
extern "C" int D_089BBFF0[1], D_089BBFF4[1];
extern "C" char D_089BBFF8[1];
extern "C" Hunt *D_08A29430;
struct V { float x, y, z, w; V(float a, float b, float c) : x(a), y(b), z(c) {} };
static inline int Kind(void)
{
    int i, j;
    for (i = 0; i < sizeof(D_089BBFF0) / sizeof(D_089BBFF0[0]); i++)
        if (D_089BBFF0[i] != -1 && D_089BBFF0[i] == g_GameState.area)
            return 1;
    for (j = 0; j < sizeof(D_089BBFF4) / sizeof(D_089BBFF4[0]); j++)
        if (D_089BBFF4[j] != -1 && D_089BBFF4[j] == g_GameState.area)
            return 2;
    return 0;
}
extern "C" void Hunting_LoadAssets(void)
{
    V v(240.0f, 136.0f, 0.0f);
    if (Kind())
        TexBank_Load(D_089BBFF8, 0x100, 0);
    D_08A29430 = new Hunt;
    func_088C41E8(D_08A29430);
}
