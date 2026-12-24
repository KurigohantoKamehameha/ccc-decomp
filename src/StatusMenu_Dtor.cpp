#include "game/layout.h"
#include "game/mem_funcs.h"
#include "game/status_menu_state_funcs.h"
#include "game/gauge_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/status_menu_globals.h"

extern "C" {
int __vec_delete(...);

void StatusMenu_Dtor(int param_1, unsigned int param_2)
{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&StatusMenu_vtable;
        StatusMenuState_Dtor((void *)(param_1 + 0xf8c), 2);
        FileBuf_Dtor(param_1 + 0xf80, 2);
        Layout_Dtor((Layout *)(int)(Layout *)(param_1 + 0xf20), 2);
        if (param_1 + 0xb10 != 0) {
            Surface_Dtor((Surface *)(void *)(param_1 + 0xed0), 2);
            Surface_Dtor((Surface *)(void *)(param_1 + 0xe80), 2);
            Surface_Dtor((Surface *)(void *)(param_1 + 0xe30), 2);
            __vec_delete(param_1 + 0xb10, 10, 0x50, Surface_Dtor, 0, 0);
        }
        if (param_1 + 0x360 != 0) {
            Gauge_Dtor(param_1 + 0xad0, 2);
            Gauge_Dtor(param_1 + 0xa90, 2);
            Surface_Dtor((Surface *)(void *)(param_1 + 0xa40), 2);
            __vec_delete(param_1 + 0x9a0, 2, 0x50, Surface_Dtor, 0, 0);
            __vec_delete(param_1 + 0x810, 5, 0x50, Surface_Dtor, 0, 0);
            __vec_delete(param_1 + 0x680, 5, 0x50, Surface_Dtor, 0, 0);
            __vec_delete(param_1 + 0x4f0, 5, 0x50, Surface_Dtor, 0, 0);
            __vec_delete(param_1 + 0x360, 5, 0x50, Surface_Dtor, 0, 0);
        }
        if (param_1 + 0xb0 != 0) {
            Gauge_Dtor(param_1 + 800, 2);
            Gauge_Dtor(param_1 + 0x2e0, 2);
            __vec_delete(param_1 + 0x240, 2, 0x50, Surface_Dtor, 0, 0);
            __vec_delete(param_1 + 0x1a0, 2, 0x50, Surface_Dtor, 0, 0);
            Surface_Dtor((Surface *)(void *)(param_1 + 0x150), 2);
            __vec_delete(param_1 + 0xb0, 2, 0x50, Surface_Dtor, 0, 0);
        }
        Layout_Delete((Layout *)(int)(Layout *)(param_1 + 0x50), 2);
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
    return;
}
}
