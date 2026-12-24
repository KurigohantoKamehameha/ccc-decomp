#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/player_funcs.h"

extern "C" {
extern const char s_player[];

void Player_SetCostume(int costumePart0, int costumePart1, int costumePart2)
{
    Actor *player = Actor_FindByName(s_player);
    if (player) {
        switch (player->id) {
        case 0:
            Actor_SetCostumeTextures(player, costumePart0, costumePart1);
            break;
        case 1:
            Actor_SetCostumeTextures3(player, costumePart0, costumePart1, costumePart2);
            break;
        }
    }
    g_Save.costumePart0 = costumePart0;
    g_Save.costumePart1 = costumePart1;
    g_Save.costumePart2 = costumePart2;
}
}
