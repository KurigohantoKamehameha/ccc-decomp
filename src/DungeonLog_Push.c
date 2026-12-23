#include "game/dungeon_hud.h"

char *strcpy(char *, const char *);
void DungeonLog_Push(struct DungeonHud *o, int p1, const char *p2, int z3, int a4, int p5) {
    int idx = o->f1390;
    o->f1190[idx] = p1;
    o->f1210[idx] = p5;
    strcpy(o->f170[idx], p2);
    idx = o->f1390;
    o->f1310[idx] = z3;
    o->f1290[idx] = ((a4 & z3) == -1) ? 0x5A : a4;
    { int next = idx + 1; o->f1398++; o->f1390 = next & 0x1F; }
}
