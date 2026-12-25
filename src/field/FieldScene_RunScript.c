#include "game/script.h"
#include "game/field_scene_funcs.h"
#include "game/script_funcs.h"

unsigned int FieldScene_RunScript(int fieldScene, int scriptId)
{
    int script;
    int tableEntry;
    int offsetPtr;
    if (((*((int *)(fieldScene + 0x5c))) != 0) && ((*((int *)(fieldScene + 0x154))) != 0)) {
        script = fieldScene + 0x80;
        offsetPtr = (tableEntry = (*((int *)(fieldScene + 0x5c))) + ((2 * scriptId) * 2));
        Script_RunAt(script, (*((int *)(fieldScene + 0xc4))) + (*((int *)offsetPtr)));
    }
    return 1;
}
