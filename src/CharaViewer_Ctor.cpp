#include "game/funcs.h"
#include "game/chara_viewer.h"
#include "game/chara_viewer_funcs.h"

extern "C" {
void Task_SetPriority(void *, int);
extern void *g_RootTask;
extern char CharaViewer_vtable[1];

CharaViewer *CharaViewer_Ctor(CharaViewer *charaViewer)
{
    Task_Ctor(charaViewer, 0);
    charaViewer->vtable = CharaViewer_vtable;
    charaViewer->scaleX = 1.5f;
    charaViewer->scaleY = 1.5f;
    charaViewer->scaleZ = 1.5f;
    charaViewer->scaleW = 1.0f;
    charaViewer->x = 350.0f;
    charaViewer->y = 10.0f;
    charaViewer->z = 0.0f;
    charaViewer->w = 1.0f;
    charaViewer->angle = 0.0f;
    charaViewer->active = 0;
    Task_AddChild((int)g_RootTask, (int)charaViewer);
    Task_SetPriority(charaViewer, 5);
    return charaViewer;
}
}
