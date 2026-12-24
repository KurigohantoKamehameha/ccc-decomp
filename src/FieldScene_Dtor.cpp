#include "game/funcs.h"
#include "game/field_scene.h"
extern "C" char FieldScene_vtable[1];
extern "C" void Script_Dtor(void *, int);

extern "C" void FieldScene_Dtor(FieldScene *fieldScene, int f)
{
    if (fieldScene) {
        fieldScene->vtable = (void *)FieldScene_vtable;
        Script_Dtor(((char *)fieldScene + 0x80), 2);
        Task_Dtor(fieldScene, 0);
        if (f & 1)
            Mem_Free(fieldScene);
    }
}
