#include "game/save.h"
#include "game/layout.h"
union Color { int word; unsigned char rgba[4]; };
extern "C" {
struct __attribute__((aligned(16))) Pos { float x, y;  Pos() {} Pos(float a, float b) { x = a; y = b; } };
extern const char *D_08A28FD4;
extern const float D_08B654F0;
extern const float D_089B85D8, D_089B85DC;
extern const int D_089BA4B8[10];
void *Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, void *, Pos *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Number_DrawEx(const int *, const Pos *, const Pos *, int, int, int, int, int, int, unsigned char, int);
inline Pos Size() { Pos r(D_089B85D8, D_089B85DC); return r; }
void Shop_DrawMoney(void *menu)
{
    Pos size;
    Layout *lay = (Layout *)((char *)menu + 0x2A0);
    Pos pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, Layout_FindPart(lay, D_08A28FD4), &pos);
    pos.x -= 7.0f * D_08B654F0 + D_08B654F0;
    pos.x -= 3.0f;
    pos.y -= 2.0f;
    Color c = Layout_GetPartColorNamed(lay, D_08A28FD4);
    int money = g_Save.money;
    Number_DrawEx(D_089BA4B8, &(size = Size()), &pos, money, 6, 1, c.word, 1, 15, 0, 0);
}
}
