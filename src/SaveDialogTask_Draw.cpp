#include "game/gfx_funcs.h"
#include "game/save_dialog_task_funcs.h"

extern "C" {
extern int D_08A29AB0;

void SaveDialogTask_Draw(int param_1)
{
    if (*(unsigned char *)(param_1 + 0x690) != '\0') {
        Gfx_DrawPoly((TexColorVertex *)&D_08A29AB0, 0, 0, 0xffffffff, 2, 0, 0.0, 0.0);
    }
    return;
}
}
