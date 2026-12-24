#include "game/vec.h"

extern "C" {
extern void *g_Number;
extern int g_PowersOfTen[7];
int Number_CountDigits(int);
void Gfx_DrawSprite(int, int, int, int, int, int, float, float, float, float, float);
}

inline void Shift(Vec2A &p, float h)
{
    p.y += h * 0.5f;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

extern "C" void Number_DrawEx(
    int *dig0, Vec2A *size, Vec2A *pos, int val, int width, int align, int col, int layer, int prio, bool pad, int col2)
{
    int *dig = dig0;
    int x = val;
    if (!g_Number)
        return;
    if (!dig)
        return;
    if (size->x <= 0.0f || size->y <= 0.0f)
        return;
    int v = 0;
    if (x >= 0) {
        v = x;
        if (v > 9999999)
            v = 9999999;
    }
    int n = Number_CountDigits(v);
    int fill = 0;
    int start = 7 - n;
    if (pad && n < width + 1)
        fill = width - n + 1;
    int sum = 0;
    for (unsigned int i = start; i < 7; i++)
        sum += g_PowersOfTen[i];
    int rem = Clamp(v, 0, sum * 9);
    int idx[7];
    unsigned char mark[7];
    for (unsigned int i = 0; i < 7; i++) {
        idx[i] = -1;
        mark[i] = 0;
    }
    int j = 0;
    for (unsigned int i = start; i < 7; i++) {
        if (j < n) {
            int d = g_PowersOfTen[i];
            int q = rem / d;
            rem = rem % d;
            idx[i] = q;
        }
        j++;
    }
    if (pad == true) {
        int at = -fill - n + 7;
        int i = 0;
        if (i < fill) {
            do {
                idx[at] = 0;
                mark[at] = 1;
                at++;
                n++;
                i++;
            } while (i < fill);
            start = 7 - n;
        }
    }
    Vec2A p;
    p.x = pos->x;
    p.y = pos->y;
    Shift(p, size->y);
    if (align == 1)
        p.x = pos->x + width * size->x - n * size->x;
    for (unsigned int i = start; i < 7; i++) {
        if (idx[i] >= 0) {
            int id = dig[idx[i]];
            int c = col;
            if (mark[i] == 1 && col2)
                c = col2;
            Gfx_DrawSprite(c, 0, 0, id, layer, prio, p.x, p.y, 1.0f, 1.0f, 0.0f);
        }
        p.x += size->x;
    }
}
