#include "game/layout.h"
#include "game/save_menu_state_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/mem_funcs.h"
#include "game/game_flag_guard_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/task_funcs.h"
#include "game/save_menu_globals.h"

extern "C" {
typedef int code();

void SaveMenu_Dtor(int param_1, unsigned int param_2)
{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&SaveMenu_vtable;
        GameFlagGuard_Restore((unsigned char *)(char *)(param_1 + 0x2ba));
        if (*(code **)(param_1 + 0x2ac) != (code *)0x0) {
            (**(code **)(param_1 + 0x2ac))();
            *(unsigned int *)(param_1 + 0x2ac) = 0;
        }
        GameFlagGuard_Dtor((void *)(param_1 + 0x2ba), 2);
        PopupDialog_Dtor((PopupDialog *)(param_1 + 0x170), 2);
        SaveMenuState_Dtor((void *)(param_1 + 0x14c), 2);
        FileBuf_Dtor(param_1 + 0x140, 2);
        FadeRect_Dtor((void *)(param_1 + 0x110), 2);
        Layout_Dtor((Layout *)(int)(Layout *)(param_1 + 0xb0), 2);
        Layout_Delete((Layout *)(int)(Layout *)(param_1 + 0x50), 2);
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
    return;
}
}
