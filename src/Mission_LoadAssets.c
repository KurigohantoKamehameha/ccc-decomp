#include "game/funcs.h"
#include "game/protos.h"
typedef struct { void *a, *b; } Assets;
typedef struct { char pad[0xB0]; char request[0x10]; int pending; } State;
extern Assets g_MissionText;
extern const char s_interface_mission_mission_dat[1], s_interface_mission_mission_mot_mob[1], s_interface_mission_mission_txb[1], Mission_Unload_method[1], Mission_UpdateMotion_method[1];
extern void Mission_SetState(void *, const char *, void *);
void Mission_LoadAssets(State *s)
{
    Assets *assets;
    char *request;
    if (s->pending)
        return;
    assets = &g_MissionText;
    g_MissionText.a = 0;
    assets->b = 0;

    int loaded = LayoutRes_Load(s_interface_mission_mission_dat, 0x43E, 1);
    request = s->request;
    if (loaded) {
        if (!ResTable_Add(s_interface_mission_mission_mot_mob, 0x43E))
            goto fail;
        if (!TexBank_Load(s_interface_mission_mission_txb, 0x272, 0))
            goto fail;
        goto success;
    }
fail:
    Mission_SetState(request, Mission_Unload_method, 0);
    goto done;
success:
    Mission_SetState(request, Mission_UpdateMotion_method, 0);
done:
    return;
}
