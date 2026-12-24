#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_funcs.h"
#include "game/task_funcs.h"
#include "game/field_scene_globals.h"

void FieldScene_Dtor(FieldScene *fieldScene, int f)
{
    if (fieldScene) {
        fieldScene->vtable = (void *)FieldScene_vtable;
        Script_Dtor((int)((char *)fieldScene + 0x80), 2);
        Task_Dtor((Task *)fieldScene, 0);
        if (f & 1)
            Mem_Free(fieldScene);
    }
}
