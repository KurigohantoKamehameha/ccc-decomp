#include "game/chara_viewer.h"
#include "game/chara_viewer_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/chara_viewer_globals.h"

void CharaViewer_Dtor(CharaViewer *charaViewer, int f)
{
    if (charaViewer) {
        charaViewer->vtable = CharaViewer_vtable;
        Task_Dtor((Task *)charaViewer, 0);
        if (f & 1)
            Mem_Free(charaViewer);
    }
}
