#include "game/funcs.h"
typedef struct ShopSt { int a, b, c, d, e; } ShopSt;
extern ShopSt g_ShopFiles;
extern char D_089BA4E0[1];
int Shop_RequestPack(void)
{
    g_ShopFiles.a = 0;
    g_ShopFiles.b = 0;
    g_ShopFiles.c = 0;
    g_ShopFiles.d = 0;
    g_ShopFiles.e = 0;
    Pak_Request(D_089BA4E0, 0, -1, 0, 0);
    return 1;
}
