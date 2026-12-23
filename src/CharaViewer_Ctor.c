#include "game/funcs.h"
#include "game/chara_viewer.h"
void Task_SetPriority(void *, int);
extern void *D_08A29A48;
extern char D_08A2CEC0[1];

CharaViewer *CharaViewer_Ctor(CharaViewer *o)
{
    List_Init(o, 0);
    o->vtable = D_08A2CEC0;
    o->f50 = 1.5f;
    o->f54 = 1.5f;
    o->f58 = 1.5f;
    o->f5C = 1.0f;
    o->x = 350.0f;
    o->y = 10.0f;
    o->z = 0.0f;
    o->f6C = 1.0f;
    o->zoom = 0.0f;
    o->active = 0;
    List_PushBack(D_08A29A48, o);
    Task_SetPriority(o, 5);
    return o;
}
