#include "game/layout.h"
#include "game/battle_hud.h"

struct P {
    float x, y, z, w;

    P() {}

    P(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

struct Color {
    unsigned char b[4];

    Color() {}

    Color(int v) { *(int *)this = v; }

    unsigned int Value()
    {
        unsigned int v = b[1] << 8 | b[0];
        v |= b[3] << 24;
        v |= b[2] << 16;
        return v;
    }
};

extern "C" {
extern int g_ResultParts[1];
void Layout_ReadPartPos3(Layout *, int, P *);
int Layout_GetPartColor(Layout *, int);
void BattleHud_DrawFiveDigits(int, int, int, unsigned int, int);

void BattleHud_DrawResultRow(BattleHud *hud, int *values, int kind)
{
    P p(0, 0, 0);
    Color d;
    int part[2];
    int i;
    if (kind == 0) {
        part[0] = g_ResultParts[23];
        part[1] = g_ResultParts[27];
    } else if (kind == 1) {
        part[0] = g_ResultParts[24];
        part[1] = g_ResultParts[28];
    } else if (kind == 2) {
        part[0] = g_ResultParts[25];
        part[1] = g_ResultParts[29];
    } else if (kind == 3) {
        part[0] = g_ResultParts[26];
        part[1] = g_ResultParts[30];
    }
    for (i = 0; i < 2; i++) {
        Layout_ReadPartPos3((Layout *)((char *)&hud->resultLayout), part[i], &p);
        d = Color(Layout_GetPartColor((Layout *)((char *)&hud->resultLayout), part[i]));
        BattleHud_DrawFiveDigits(values[i], (int)p.x, (int)p.y, d.Value(), 0);
    }
}
}
