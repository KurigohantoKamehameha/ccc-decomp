#include "game/area_shape.h"

extern "C" AreaShape *Mem_New(int);
extern "C" int DList_Init(void *);

extern "C" AreaShape *AreaShape_New(void *shape)
{
    AreaShape *r = Mem_New(sizeof(AreaShape));
    DList_Init(&r->node);
    r->node.data = r;
    r->flags = 0;
    r->shape = shape;
    r->fieldObj = 0;
    r->owner = 0;
    return r;
}
