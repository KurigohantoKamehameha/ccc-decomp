#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
typedef unsigned int undefined4;
undefined4 MainMenu_GetInstance(void);
void MainMenu_Draw(int param_1);
void Event_Draw(undefined4 param_1);
void RenderTask_DrawAll(int param_1);
void BgField_DrawCurrent(void);

void FieldScene_Draw(int param_1)
{
    int iVar1;
    int new_var;
    undefined4 uVar2;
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
        uVar2 = MainMenu_GetInstance();
        MainMenu_Draw(uVar2);
    }
    return;
}
}
