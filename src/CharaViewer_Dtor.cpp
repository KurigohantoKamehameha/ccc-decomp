#include "game/funcs.h"
#include "game/chara_viewer.h"
extern "C" char CharaViewer_vtable[1];

extern "C" void CharaViewer_Dtor(struct CharaViewer *t, int f)
{
    if (t) {
        t->vtable = CharaViewer_vtable;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
