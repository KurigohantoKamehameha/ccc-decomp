#include "game/layout.h"

typedef struct PartPos {
    float x, y;
} PartPos;

typedef struct PartVec {
    float x, y, z, w;
} PartVec;

void func_088B76D0(Layout *, int, PartVec *);

void Layout_GetPartPos(Layout *layout, int part, PartPos *pos)
{
    PartVec vec;
    if (layout->mob == 0 || part < 0) return;
    func_088B76D0(layout, part, &vec);
    pos->x = vec.x;
    pos->y = vec.y;
}
