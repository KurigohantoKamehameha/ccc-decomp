#include "game/save.h"

typedef struct M { char p[0x34]; unsigned char b; } M;
extern M *g_Shop;
extern void Field_RunScript(int);
void Shop_Close(void)
{
    if (g_Shop) {
        g_Shop->b = 1;
        g_Shop = 0;
    }
    Field_RunScript(0);
    g_GameState.flags &= ~0x100000;
}
