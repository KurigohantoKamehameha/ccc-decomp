#include "game/screen_state.h"
#include "game/mission.h"
#include "game/layout_res_funcs.h"
#include "game/mission_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/mission_globals.h"

extern "C" {
typedef struct Assets {
    void *a, *b;
} Assets;

extern const char s_interface_mission_mission_dat[1], s_interface_mission_mission_mot_mob[1],
    s_interface_mission_mission_txb[1];
extern const ScreenStateFunc Mission_Unload_method;
extern const ScreenStateFunc Mission_UpdateMotion_method;

void Mission_LoadAssets(Mission *mission)
{
    Assets *assets;
    char *request;
    if (mission->state.phase)
        return;
    assets = ((Assets *)&g_MissionText);
    ((Assets *)&g_MissionText)->a = 0;
    assets->b = 0;

    int loaded = (int)LayoutRes_Load(s_interface_mission_mission_dat, 0x43E, (void *)1);
    request = ((char *)&mission->state);
    if (loaded) {
        if (!ResTable_Add(s_interface_mission_mission_mot_mob, 0x43E))
            goto fail;
        if (!TexBank_Load((char *)s_interface_mission_mission_txb, 0x272, 0))
            goto fail;
        goto success;
    }
fail:
    Mission_SetState((ScreenState *)request, Mission_Unload_method, 0);
    goto done;
success:
    Mission_SetState((ScreenState *)request, Mission_UpdateMotion_method, 0);
done:
    return;
}
}
