#include "game/addr.h"
#include "game/day_funcs.h"
#include "game/day_result_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/day_result_globals.h"

int LayoutScript_SetLayer(void *mob, int layer);

void DayResult_LoadAssets(void)

{
    int iVar1;
    void *pvVar2;
    void *p0;
    float local_20[4];

    local_20[0] = 240.0;
    local_20[1] = 136.0;
    local_20[2] = 0.0;
    TexBank_Load("interface/dayresult/day_result00.txb", 0x11b, 0);
    LayoutRes_Load("interface/dayresult/dayresult.dat", 0x36, 0x1);
    ResTable_Add("interface/dayresult/0000.mob", 0x17);
    iVar1 = (Addr)LayoutRes_Get(0x36, 1);
    Mob_MoveRootParts((Script *)AS_POINTER(iVar1), (const Vec3A *)local_20);
    pvVar2 = LayoutRes_Get(0x36, 1);
    Mob_SetFrame((Script *)pvVar2, 0x11b);
    pvVar2 = LayoutRes_Get(0x36, 1);
    Mob_SetPriority((Script *)pvVar2, 0);
    pvVar2 = LayoutRes_Get(0x36, 1);
    LayoutScript_SetLayer(pvVar2, 1);
    pvVar2 = 0x0;
    p0 = Mem_New(0xd0);
    if (p0 != 0x0) {
        DayResult_Ctor((DayResult *)p0);
        pvVar2 = p0;
    }
    g_DayResult = pvVar2;
    DayResult_SetupMob((DayResult *)pvVar2);
    Task_SetEnabled((Task *)g_DayResult, '\0');
    iVar1 = Day_GetRound();
    if (iVar1 != -1) {
        LoadScreen_SetMode(0);
        SgPack_Request();
    }
    return;
}
