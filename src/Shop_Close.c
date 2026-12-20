#include "game/save.h"

typedef struct M { char p[0x34]; unsigned char b; } M;
extern M *D_08A28F48;
extern void func_089686DC(int);
void Shop_Close(void)
{
    if (D_08A28F48) {
        D_08A28F48->b = 1;
        D_08A28F48 = 0;
    }
    func_089686DC(0);
    g_GameState.flags &= ~0x100000;
}
