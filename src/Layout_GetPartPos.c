#include "game/layout.h"
#include "game/vec.h"

void func_088B76D0(Layout *, int, Vec4 *);

void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos)
{
    Vec4 vec;
    if (layout->mob == 0 || part < 0) return;
    func_088B76D0(layout, part, &vec);
    pos->x = vec.x;
    pos->y = vec.y;
}
