#include "game/chara_rotation_list.h"
#include "game/chara_rotation_list_funcs.h"
#include "game/chara_rotation_list_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CharaRotationList_Ctor(CharaRotationList *list)
{
    list->vtable = &CharaRotationList_vtable;
    list->entries = 0;
    list->count = 0;
    list->active = 1;
    return list;
}

#ifdef __cplusplus
}
#endif
