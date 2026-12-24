#include "game/select.h"
#include "game/field_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/select_funcs.h"
#include "game/task_funcs.h"
#include "game/select_globals.h"

extern "C" {

int Select_Show(void)
{
    if (!D_08A29524)
        return 0;
    FieldUi_Disable(0);
    Field_RunScript(2);
    Task_SetEnabled((Task *)D_08A29524, 1);
    ((Select *)D_08A29524)->step = 0;
    ((Select *)D_08A29524)->targetRow = (int)Select_GetCurrentArea((Select *)D_08A29524);
    ((Select *)D_08A29524)->row = 0;
    ((Select *)D_08A29524)->previousRow = 0;
    Select_PositionCursor((Select *)D_08A29524, 0);
    return 1;
}
}
