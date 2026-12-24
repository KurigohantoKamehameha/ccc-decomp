#include "game/battle_prop.h"

struct Mat { int m[16]; };
struct Item { char p[0x40]; Mat m; char q[0x1C0]; void Set(Mat v) { m = v; } void SetR(const Mat &v) { m = v; } void SetC(Mat v) { Mat t = v; m = t; } };
struct List { Item *items; char p[0x490]; int count; Item *At(int i) { return &items[i]; } };

extern "C" void BattleProp_SetMatrix(BattleProp *s, Mat src)
{
    if (((List *)s->model))
        for (int i = 0; i < ((List *)s->model)->count; i++) {
            Item *it = ((List *)s->model)->At(i);
            if (it)
                it->m = src;
        }
}
