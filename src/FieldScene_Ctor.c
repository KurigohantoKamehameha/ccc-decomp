#include "game/funcs.h"
#include "game/script.h"
#include "game/field_scene.h"
extern void *FieldScene_vtable[];
FieldScene *FieldScene_Ctor(FieldScene *o, unsigned char k)
{
    int i;
    List_Init(o, 0);
    o->vtable = FieldScene_vtable;
    o->flags = 0;
    o->f4C = 0;
    o->areaId = -1;
    o->pointTable = 0;
    o->pointNames = 0;
    o->scriptTable = 0;
    o->subScript = -1;
    o->f74 = 0;
    o->screenTask = 0;
    Script_Init(((char *)&o->script));
    o->f1D0 = 0;
    o->f1D4 = 0;
    o->f1D8 = 0;
    o->f160 = -1;
    o->trapFlags = 0;
    for (i = 0; i < 4; i++) {
        o->enemyIds[i] = -1;
        o->charaIds[i] = -1;
        o->unitParams[i] = 0;
        o->f198[i] = -1;
        o->modelVariants[i] = 1;
        o->costumes[i] = -1;
        o->f188[i] = 0;
    }
    o->f1C8 = 0x82;
    o->f1CC = 0;
    o->f1EC = 0;
    o->f1F0 = k;
    o->f1F1 = 0;
    o->fadeState = 0;
    o->fadeTime = 0;
    o->whiteFade = 0;
    o->f200 = 0;
    return o;
}
