#include "game/day_result.h"

typedef struct Mob { int f0; void *parts; } Mob;

typedef struct E { int a; int b; } E;
typedef struct T { char p[0x2C]; E e[8]; } T;
extern T *D_08B64370;
extern char D_089BC5BC[], D_089BC5C4[], D_089BC5D4[];
int func_08805944(void);
int sprintf(char *, const char *, ...);
int Mob_FindPart(void *, const char *);
void Mob_SetPartFrame(void *, int, int);
void Mob_SetPartImage(void *, int, int, int);
void DayResult_SetNumberDigits(DayResult *o)
{
    char buf[16];
    int n = func_08805944();
    int i;
    i = 0;
    if (n >= i) {
        i = n;
        if (7 < i) i = 7;
    }
    sprintf(&buf[8], D_089BC5BC, D_08B64370->e[i].a);
    i = Mob_FindPart(((Mob *)o->mob)->parts, D_089BC5C4);
    if (i != -1) {
        Mob_SetPartFrame(((Mob *)o->mob)->parts, i, 0x134);
        Mob_SetPartImage(((Mob *)o->mob)->parts, i, 0, buf[8] + 0x133FFFE);
    }
    i = Mob_FindPart(((Mob *)o->mob)->parts, D_089BC5D4);
    if (i != -1) {
        Mob_SetPartFrame(((Mob *)o->mob)->parts, i, 0x134);
        Mob_SetPartImage(((Mob *)o->mob)->parts, i, 0, buf[9] + 0x133FFFE);
    }
}
