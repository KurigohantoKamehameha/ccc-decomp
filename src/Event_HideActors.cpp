#include "game/actor_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/event_funcs.h"

#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif

void Event_HideActors(int arg0)
{
    int temp_a0;
    int var_s2;
    void *temp_v0;

    var_s2 = 0;
loop_1:
    if (var_s2 < ActorMgr_Count(-1)) {
        temp_v0 = Actor_GetAt(var_s2);
        if ((temp_v0 != NULL) && (CharaId_IsEnemy((*(int *)((char *)temp_v0 + 0x14))) != 0)) {
            temp_a0 = (*(int *)((char *)temp_v0 + 0x40));
            if (!(temp_a0 & 0x4000)) {
                (*(int *)((char *)temp_v0 + 0x40)) = (int)(temp_a0 | 0x4000);
                Event_AddHiddenActor((Event *)arg0, (Actor *)temp_v0);
            }
        }
        var_s2 += 1;
        goto loop_1;
    }
}

#ifdef __cplusplus
}
#endif
