#include "game/battle.h"
#include "game/script.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/list_funcs.h"
#include "game/script_funcs.h"

extern "C" {
typedef struct Camera Camera;

typedef struct Display
{
    unsigned int flags;
    char pad04[0x140];
    unsigned char alpha;
} Display;

typedef struct BattleOwner
{
    char pad00[0x3F0];
    Display display;
} BattleOwner;

extern Camera *g_Camera;
extern int *g_BattleFadeEffect;

void BattleUnit_ClearEvents(BattleUnit *action, int arg1)
{
    BattleUnit_ReleaseHougu(action);
    List_ClearNoFail_0899EFF8((ListHead *)&action->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&action->messages);
    List_ClearNoFail_0899F058((ListHead *)&action->cameraEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&action->events11DC);
    List_ClearNoFail_0899F118((ListHead *)&action->events11E0);
    List_ClearNoFail_0899F178((ListHead *)&action->events11E8);
    List_ClearNoFail_0899F1D8((ListHead *)&action->events11EC);
    List_ClearNoFail_0899F238((ListHead *)&action->effectEvents);
    List_ClearNoFail_0899F298((ListHead *)&action->events11F4);
    List_ClearNoFail_0899F2F8((ListHead *)&action->events11F8);
    List_ClearNoFail_0899F358((ListHead *)&action->events11FC);
    List_ClearNoFail_0899F3B8((ListHead *)&action->events1200);
    List_ClearNoFail_0899F418((ListHead *)&action->handEvents);
    List_ClearNoFail_0899F478((ListHead *)&action->weaponEvents);
    List_ClearNoFail_0899F4D8((ListHead *)&action->events120C);
    List_ClearNoFail_0899F538((ListHead *)&action->events1210);
    List_ClearNoFail_0899F598((ListHead *)&action->events1214);
    List_ClearNoFail_0899F5F8((ListHead *)&action->events1218);
    List_ClearNoFail_0899F658((ListHead *)&action->events121C);
    List_ClearNoFail_0899F6B8((ListHead *)&action->events1220);
    List_ClearNoFail_0899F718((ListHead *)&action->events1224);
    List_ClearNoFail_0899F778((ListHead *)&action->events1228);
    List_ClearNoFail_0899F7D8((ListHead *)&action->events122C);
    List_ClearNoFail_0899F838((ListHead *)&action->moveEvents);
    List_ClearNoFail_0899F898((ListHead *)&action->events1234);
    List_ClearNoFail_0899F8F8((ListHead *)&action->events1238);
    List_ClearNoFail_0899F958((ListHead *)&action->events123C);
    List_ClearNoFail_0899F9B8((ListHead *)&action->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&action->events1244);
    BattleUnit_DeleteAllEffects(action);
    GameCamera_HaltShake((GameCamera *)g_Camera);
    BattleUnit_Show(action, 1, 0, 0);
    BattleUnit_Show(action, 1, 1, 0);

    Battle *battle = Battle_Get();
    if (battle) {
        battle->timeFlags &= ~1;
    }
    BattleUnit_ResetWeapons(action, 1);
    if (BattleEffect_GetFieldSlot() == 3) {
        BattleUnit_ChangeField(action, -1, 0);
    }

    g_BattleFadeEffect[1] = g_BattleFadeEffect[0] = -1;

    BattleUnit_Hold(action, 0, 0, 0);
    BattleUnit_Hold(action, 0, 1, 0);
    BattleUnit_StartFieldFade(action, 1, 0, 0);
    Display *display = &((BattleOwner *)action->actor)->display;
    action->fadeFlags = 0;
    display->alpha = 0xFF;
    display->flags |= 0x40;
    BattleUnit_MoveTo((Unit *)action, 1, 0, 0, 0.0f, 0.0f, 0.0f);
    BattleUnit_StartAction(action, 0);
    Script_Update((Script *)action->script, 1);
}
}
