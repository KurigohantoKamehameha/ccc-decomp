#include "game/funcs.h"
#include "game/script.h"
#include "game/field_scene.h"

extern "C" void FieldScene_RunSubScript(FieldScene *p0)
{
    if (!(p0->subScript == -1)) {
        Script_PrepareSub((Script *)(((char *)p0 + 128)), p0->subScript);
        Script_RunAt((Script *)(((char *)p0 + 128)), (int *)((unsigned int *)(p0->script.pc)));
    }
    return;
}
