#include "game/funcs.h"
#include "game/chara_viewer.h"

extern "C" {
void Task_SetPriority(void *, int);
extern void *g_RootTask;
extern char CharaViewer_vtable[1];

CharaViewer *CharaViewer_Ctor(CharaViewer *o)
{
    Task_Ctor(o, 0);
    o->vtable = CharaViewer_vtable;
    o->scaleX = 1.5f;
    o->scaleY = 1.5f;
    o->scaleZ = 1.5f;
    o->scaleW = 1.0f;
    o->x = 350.0f;
    o->y = 10.0f;
    o->z = 0.0f;
    o->w = 1.0f;
    o->angle = 0.0f;
    o->active = 0;
    Task_AddChild((int)g_RootTask, (int)o);
    Task_SetPriority(o, 5);
    return o;
}
}
