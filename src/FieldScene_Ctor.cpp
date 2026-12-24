#include "game/script.h"
#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/script_funcs.h"
#include "game/task_funcs.h"
#include "game/field_scene_globals.h"

extern "C" {

FieldScene *FieldScene_Ctor(FieldScene *fieldScene, unsigned char k)
{
    int i;
    Task_Ctor((Task *)fieldScene, 0);
    fieldScene->vtable = FieldScene_vtable;
    fieldScene->flags = 0;
    fieldScene->state = 0;
    fieldScene->areaId = -1;
    fieldScene->pointTable = 0;
    fieldScene->pointNames = 0;
    fieldScene->scriptTable = 0;
    fieldScene->subScript = -1;
    fieldScene->redEnemyWins = 0;
    fieldScene->screenTask = 0;
    Script_Init(&fieldScene->script);
    fieldScene->battle.outcome = 0;
    fieldScene->battle.actionCount = 0;
    fieldScene->battle.perfectFlags = 0;
    fieldScene->battle.battleId = -1;
    fieldScene->battle.flags = 0;
    for (i = 0; i < 4; i++) {
        fieldScene->battle.slotIds[i] = -1;
        fieldScene->battle.paramIds[i] = -1;
        fieldScene->battle.unitParams[i] = 0;
        fieldScene->battle.f38[i] = -1;
        fieldScene->battle.modelVariants[i] = 1;
        fieldScene->battle.costumes[i] = -1;
        fieldScene->battle.paramOffsets[i] = 0;
    }
    fieldScene->battle.battleArea = 0x82;
    fieldScene->battle.turnLimit = 0;
    fieldScene->f1EC = 0;
    fieldScene->skipNext = k;
    fieldScene->padToggle = 0;
    fieldScene->fadeOutFrames = 0;
    fieldScene->fadeInFrames = 0;
    fieldScene->whiteFade = 0;
    fieldScene->scriptFlag = 0;
    return fieldScene;
}
}
