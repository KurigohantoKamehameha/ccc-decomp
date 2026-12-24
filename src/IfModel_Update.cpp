#include "game/if_model_funcs.h"
#include "game/mob_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Pak_PendingCount(int);

void IfModel_Update(void *model)
{
    int temp_a0;

    temp_a0 = (*(int *)((char *)model + 0x50));
    switch (temp_a0) {
    case 0:
        if (Pak_PendingCount(temp_a0) == 0) {
            IfModel_LoadAssets((IfModel *)model);
            (*(int *)((char *)model + 0x50)) = 0xA;
        case 10:
            Mob_Update((Mob *)(*(void **)((char *)model + 0x48)));
            Mob_UpdateParts((MobLayout *)(*(int *)((char *)((*(void **)((char *)model + 0x48))) + 4)), 0, 0, 0);
            IfModel_UpdateStub(model);
        }
        return;
    }
}

#ifdef __cplusplus
}
#endif
