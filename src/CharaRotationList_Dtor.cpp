#include "game/chara_rotation_list.h"
#include "game/chara_rotation_list_funcs.h"
#include "game/mem_funcs.h"
#include "game/chara_rotation_list_globals.h"
extern "C" char D_08A2D460[1];

void CharaRotationList_Dtor(CharaRotationList *list, int f)
{
    if (list) {
        list->vtable = (void *)CharaRotationList_vtable;
        CharaRotationList_Clear(list);
        list->vtable = (void *)D_08A2D460;
        if (f & 1)
            Mem_Free(list);
    }
}
