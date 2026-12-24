#include "game/day_result.h"
#include "game/mob.h"

extern "C" {
typedef struct E {
    int a;
    int b;
} E;

typedef struct T {
    char p[0x2C];
    E e[8];
} T;

extern T *g_CameraParams;
extern char D_089BC5BC[], D_089BC5C4[], D_089BC5D4[];
int Day_GetRound(void);
int sprintf(char *, const char *, ...);
int Mob_FindPart(void *, const char *);
void Mob_SetPartFrame(void *, int, int);
void Mob_SetPartImage(void *, int, int, int);

void DayResult_SetNumberDigits(DayResult *dayResult)
{
    char buf[16];
    int n = Day_GetRound();
    int i;
    i = 0;
    if (n >= i) {
        i = n;
        if (7 < i)
            i = 7;
    }
    sprintf(&buf[8], D_089BC5BC, g_CameraParams->e[i].a);
    i = Mob_FindPart(((Mob *)dayResult->mob)->layout, D_089BC5C4);
    if (i != -1) {
        Mob_SetPartFrame(((Mob *)dayResult->mob)->layout, i, 0x134);
        Mob_SetPartImage(((Mob *)dayResult->mob)->layout, i, 0, buf[8] + 0x133FFFE);
    }
    i = Mob_FindPart(((Mob *)dayResult->mob)->layout, D_089BC5D4);
    if (i != -1) {
        Mob_SetPartFrame(((Mob *)dayResult->mob)->layout, i, 0x134);
        Mob_SetPartImage(((Mob *)dayResult->mob)->layout, i, 0, buf[9] + 0x133FFFE);
    }
}
}
