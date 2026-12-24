#include "game/funcs.h"
typedef struct MenuPack {
    char pad0[0x4C];
    int index;
    int state;
} MenuPack;

extern const char *g_IfModelNames[1];
extern const char D_089B6418[1];
void LoadScreen_SetMode(int);
int sprintf(char *, const char *, ...);

void IfModel_BeginLoad(MenuPack *menu, int index)
{
    char path[256];
    menu->state = 0; menu->index = index;
    LoadScreen_SetMode(0);
    sprintf(path, D_089B6418, g_IfModelNames[index]);
    Pak_Request(path, 0, -1, 0, 0);
}
