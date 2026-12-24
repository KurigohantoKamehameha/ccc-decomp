#include "game/script.h"
#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/script_funcs.h"

void FieldScene_RunSubScript(FieldScene *fieldScene)
{
    if (!(fieldScene->subScript == -1)) {
        Script_PrepareSub((Script *)(((char *)fieldScene + 128)), fieldScene->subScript);
        Script_RunAt((Script *)(((char *)fieldScene + 128)), (int *)((unsigned int *)(fieldScene->script.pc)));
    }
    return;
}
