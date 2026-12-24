#include "game/bg_field_funcs.h"
#include "game/chara_res_funcs.h"
#include "game/event_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/render_task_funcs.h"

extern "C" {
void MainMenu_Draw(int param_1);

void FieldScene_Draw(int param_1)
{
    int iVar1;
    int new_var;
    unsigned int uVar2;
    iVar1 = CharaRes_AllReady();
    if (iVar1 != 0) {
        iVar1 = Event_Get();
        if (iVar1 == 0) {
            RenderTask_DrawAll(param_1 + 0x80);
            iVar1 = *((int *)(param_1 + 0x4c));
        } else {
            uVar2 = Event_Get();
            Event_Draw(uVar2);
            iVar1 = *((int *)(param_1 + 0x4c));
        }
        new_var = iVar1;
        if (new_var < 8) {
            if (iVar1 < 7) {
                return;
            }
        } else if (new_var != 0xd) {
            return;
        }
        BgField_DrawCurrent();
        uVar2 = (unsigned int)MainMenu_GetInstance();
        MainMenu_Draw(uVar2);
    }
    return;
}
}
