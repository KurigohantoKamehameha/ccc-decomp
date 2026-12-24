#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
void Actor_SetCostumeTextures(void *, int, int);
void Actor_SetCostumeTextures3(void *, int, int, int);
extern int s_player;

void Player_SetCostume(int costumePart0, int costumePart1, int costumePart2)
{
    int temp_a1;
    int temp_v0;

    temp_v0 = Actor_FindByName((int) &s_player);
    if (temp_v0 != 0) {
        temp_a1 = (*(int *)((char *)temp_v0 + 0x14));
        switch (temp_a1) {
        case 0:
            Actor_SetCostumeTextures((void *) temp_v0, costumePart0, costumePart1);
            break;
        case 1:
            Actor_SetCostumeTextures3((void *) temp_v0, costumePart0, costumePart1, costumePart2);
            break;
        }
    }
    g_Save.costumePart0 = costumePart0;
    g_Save.costumePart1 = costumePart1;
    g_Save.costumePart2 = costumePart2;
}

#ifdef __cplusplus
}
#endif
