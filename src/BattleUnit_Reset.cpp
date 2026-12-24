#include "game/battle.h"
#include "game/vec.h"

extern "C" {

extern int g_UnitVoicesPlayed;
void *memset(void *, int, int);
void List_ClearNoFail_0899EFF8(void *); void List_ClearNoFail_0899FA78(void *); void List_ClearNoFail_0899FE38(void *); void List_ClearNoFail_0899FEF8(void *);
void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F118(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F1D8(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F418(int *); void List_ClearNoFail_0899F478(int *); void List_ClearNoFail_0899F4D8(int *); void List_ClearNoFail_0899F538(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F718(int *); void List_ClearNoFail_0899F778(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F838(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *);
void BattleUnit_Reset(BattleUnit *unit, int side)
{
    Vec3WA z;
    unit->side = side;
    unit->kind = -1;
    unit->role = 0;
    unit->baseId = 0x22;
    z.x = z.y = z.z = 0.0f;
    unit->position = z;
    unit->rotation = z;
    unit->state = unit->lastState = -1;
    unit->frame = 0;
    unit->moveStart = unit->moveTarget = unit->position;
    unit->moveTime = 0;
    unit->moveLength = 0;
    unit->turnTarget = 0;
    unit->turnMode = 0;
    unit->turnPoint = z;
    unit->turnStep = 0.0f;
    unit->foeIndex = -1;
    List_ClearNoFail_0899EFF8(&unit->pendingEntries);
    List_ClearNoFail_0899FA78(&unit->messages);
    memset(&unit->ailmentFlags, 0, 0xFE4);
    unit->actionAtk = -1;
    unit->fadeFlags = 0;
    unit->fadeFrame = 0;
    unit->fadeFrames = 0;
    unit->totalDamage = unit->fadeKind = 0;
    unit->uses = 0;
    unit->f128 = -1;
    unit->savedPosition = z;
    unit->positionSaved = 0;
    unit->speed = 2.0f;
    unit->frames = 10;
    unit->reactFlags = unit->held = 0;
    unit->condFlags = 0;
    unit->chainRateBonus = unit->chargeLevel = 0;
    unit->propVisible = 0;
    List_ClearNoFail_0899FE38(&unit->patterns);
    List_ClearNoFail_0899F058(&unit->cameraEvents);
    List_ClearNoFail_0899F0B8(&unit->events11DC);
    List_ClearNoFail_0899F118(&unit->events11E0);
    List_ClearNoFail_0899F178(&unit->events11E8);
    List_ClearNoFail_0899F1D8(&unit->events11EC);
    List_ClearNoFail_0899F238(&unit->effectEvents);
    List_ClearNoFail_0899F298(&unit->events11F4);
    List_ClearNoFail_0899F2F8(&unit->events11F8);
    List_ClearNoFail_0899F358(&unit->events11FC);
    List_ClearNoFail_0899F3B8(&unit->events1200);
    List_ClearNoFail_0899F418(&unit->handEvents);
    List_ClearNoFail_0899F478((&unit->weaponEvents));
    List_ClearNoFail_0899F4D8(&unit->events120C);
    List_ClearNoFail_0899F538(&unit->events1210);
    List_ClearNoFail_0899F598(&unit->events1214);
    List_ClearNoFail_0899F5F8(&unit->events1218);
    List_ClearNoFail_0899F658(&unit->events121C);
    List_ClearNoFail_0899F6B8(&unit->events1220);
    List_ClearNoFail_0899F718((&unit->events1224));
    List_ClearNoFail_0899F778(&unit->events1228);
    List_ClearNoFail_0899F7D8(&unit->events122C);
    List_ClearNoFail_0899F838(&unit->moveEvents);
    List_ClearNoFail_0899F898(&unit->events1234);
    List_ClearNoFail_0899F8F8(&unit->events1238);
    List_ClearNoFail_0899F958(&unit->events123C);
    List_ClearNoFail_0899F9B8(&unit->textEvents);
    List_ClearNoFail_0899FA18(&unit->events1244);
    unit->turnDamage = 0;
    unit->ready = 0;
    unit->hitCount = 0;
    unit->damageTotal = 0;
    unit->hitFlags = 0;
    unit->houguUses = 0;
    unit->active = 0;
    unit->camBank = 0;
    List_ClearNoFail_0899FEF8(&unit->effectHandles);
    g_UnitVoicesPlayed = 0;
}
}
