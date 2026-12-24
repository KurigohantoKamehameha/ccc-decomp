#include "game/funcs.h"
#include "game/save.h"
#include "game/event_res.h"

extern "C" {
int CharaParam_FindIndex(int);
void CharaPack_Spawn(
    int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, unsigned char, int, int, unsigned char);

void EventRes_AddActor(EventRes *eventRes, int kind, int a2, int a3)
{
    int val;
    int id;
    int i;
    if (eventRes->actorCount >= 10)
        return;
    switch (kind) {
    case 0x98:
        val = Var_Get(0xD);
        break;
    case 0:
    case 1:
        val = g_Save.playerOutfit = Var_Get(0x12);
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        val = g_Save.servantCostume = Var_Get(0x13);
        break;
    case 2:
        val = Var_Get(0xE);
        break;
    case 3:
        val = Var_Get(0xF);
        break;
    case 4:
        val = Var_Get(0x10);
        break;
    case 11:
        val = Var_Get(0x11);
        break;
    default:
        val = -1;
        break;
    }
    id = eventRes->actorCount + 100;
    for (i = 0; i < 10; i++) {
        if (eventRes->actors[i].handle < 0) {
            eventRes->actors[i].handle = kind;
            eventRes->actors[i].id = a3;
            break;
        }
    }
    CharaPack_Spawn(1, id, kind, 4, -1, CharaParam_FindIndex(kind), 1, 0, 1, 0, val, a2, -1, 0, 0, 1, 0, 0, 1);
    eventRes->actorCount++;
}
}
