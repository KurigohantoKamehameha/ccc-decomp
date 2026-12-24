#include "game/chara_viewer.h"
#include "game/chara_viewer_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/chara_viewer_globals.h"

extern "C" {

CharaViewer *CharaViewer_Ctor(CharaViewer *charaViewer)
{
    Task_Ctor((Task *)charaViewer, 0);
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
    Task_AddChild((Task *)g_RootTask, (Task *)charaViewer);
    Task_SetPriority((Task *)charaViewer, 5);
    return charaViewer;
}
}
