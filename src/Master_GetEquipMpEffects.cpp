#include "game/actor.h"
#include "game/chara_funcs.h"
#include "game/equip_funcs.h"
#include "game/master_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Master_GetEquipMpEffects(Actor *actor, int *arg1, int *arg2, int arg3)
{
    short temp_a0;
    short temp_a0_2;
    short temp_a1;
    short temp_s2_2;
    void *temp_s2;

    *arg1 = 0;
    *arg2 = 0;
    if (Chara_GetKind(actor) == 0) {
        temp_s2 = actor->data;
        temp_a0 = (*(short *)((char *)temp_s2 + 0xA));
        if (temp_a0 != -1) {
            temp_a1 = (*(short *)((char *)temp_s2 + 0xC));
            if (temp_a1 != -1) {
                *arg1 = (*(int *)((char *)(Equip_Find(temp_a0, temp_a1)) + 0x48));
            }
        }
        temp_a0_2 = (*(short *)((char *)temp_s2 + 0xE));
        if (temp_a0_2 != -1) {
            temp_s2_2 = (*(short *)((char *)temp_s2 + 0x10));
            if (temp_s2_2 != -1) {
                *arg2 = (*(int *)((char *)(Equip_Find(temp_a0_2, temp_s2_2)) + 0x48));
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
