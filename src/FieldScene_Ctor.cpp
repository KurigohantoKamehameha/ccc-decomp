#include "game/funcs.h"
#include "game/script.h"
#include "game/field_scene.h"

extern "C" {
extern void *FieldScene_vtable[];

FieldScene *FieldScene_Ctor(FieldScene *o, unsigned char k)
{
    int i;
    Task_Ctor(o, 0);
    o->vtable = FieldScene_vtable;
    o->flags = 0;
    o->state = 0;
    o->areaId = -1;
    o->pointTable = 0;
    o->pointNames = 0;
    o->scriptTable = 0;
    o->subScript = -1;
    o->redEnemyWins = 0;
    o->screenTask = 0;
    Script_Init(&o->script);
    o->battle.outcome = 0;
    o->battle.actionCount = 0;
    o->battle.perfectFlags = 0;
    o->battle.battleId = -1;
    o->battle.flags = 0;
    for (i = 0; i < 4; i++) {
        o->battle.slotIds[i] = -1;
        o->battle.paramIds[i] = -1;
        o->battle.unitParams[i] = 0;
        o->battle.f38[i] = -1;
        o->battle.modelVariants[i] = 1;
        o->battle.costumes[i] = -1;
        o->battle.paramOffsets[i] = 0;
    }
    o->battle.battleArea = 0x82;
    o->battle.turnLimit = 0;
    o->f1EC = 0;
    o->skipNext = k;
    o->padToggle = 0;
    o->fadeOutFrames = 0;
    o->fadeInFrames = 0;
    o->whiteFade = 0;
    o->scriptFlag = 0;
    return o;
}
}
