#include "game/save.h"

extern "C" {
extern char D_08A201E0[];
extern char **g_PropModels;
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
char *FieldModel_New(char *, int, short, int, float);

int PropTable_Load(int id, int slot, int a, int b)
{
    char buf[0x100];
    sprintf(buf, D_08A201E0, g_GameState.area, id);
    g_PropModels[slot] = FieldModel_New(buf, a, b, 0, 0.1f);
    if (g_PropModels[slot] == 0)
        return 0;
    strcpy(g_PropModels[slot] + 4, buf);
    return 1;
}
}
