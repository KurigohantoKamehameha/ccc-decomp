#include "game/save.h"

extern char D_08A201E0[];
extern char **D_08A2B5F8;
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
char *FieldModel_New(char *, int, short, int, float);
int PropTable_Load(int id, int slot, int a, int b)
{
    char buf[0x100];
    sprintf(buf, D_08A201E0, g_GameState.area, id);
    D_08A2B5F8[slot] = FieldModel_New(buf, a, b, 0, 0.1f);
    if (D_08A2B5F8[slot] == 0) return 0;
    strcpy(D_08A2B5F8[slot] + 4, buf);
    return 1;
}
