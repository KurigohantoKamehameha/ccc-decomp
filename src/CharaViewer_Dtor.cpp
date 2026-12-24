#include "game/funcs.h"
#include "game/chara_viewer.h"
extern "C" char CharaViewer_vtable[1];

extern "C" void CharaViewer_Dtor(CharaViewer *charaViewer, int f)
{
    if (charaViewer) {
        charaViewer->vtable = CharaViewer_vtable;
        Task_Dtor(charaViewer, 0);
        if (f & 1)
            Mem_Free(charaViewer);
    }
}
