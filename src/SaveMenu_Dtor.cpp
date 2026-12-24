#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"

extern "C" {
typedef int code();
extern int SaveMenu_vtable;
void PopupDialog_Dtor(int param_1, unsigned int param_2);
void GameFlagGuard_Dtor(int param_1, unsigned int param_2);
void GameFlagGuard_Restore(char *param_1);
void FadeRect_Dtor(int param_1, unsigned int param_2);
void SaveMenuState_Dtor(int param_1, unsigned int param_2);

void SaveMenu_Dtor(int param_1, unsigned int param_2)
{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&SaveMenu_vtable;
        GameFlagGuard_Restore((char *)(param_1 + 0x2ba));
        if (*(code **)(param_1 + 0x2ac) != (code *)0x0) {
            (**(code **)(param_1 + 0x2ac))();
            *(unsigned int *)(param_1 + 0x2ac) = 0;
        }
        GameFlagGuard_Dtor(param_1 + 0x2ba, 2);
        PopupDialog_Dtor(param_1 + 0x170, 2);
        SaveMenuState_Dtor(param_1 + 0x14c, 2);
        FileBuf_Dtor(param_1 + 0x140, 2);
        FadeRect_Dtor(param_1 + 0x110, 2);
        Layout_Dtor((int)(Layout *)(param_1 + 0xb0), 2);
        Layout_Delete((int)(Layout *)(param_1 + 0x50), 2);
        Task_Dtor((void *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
    return;
}
}
