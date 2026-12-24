#include "game/battle.h"
#include "game/vec.h"

extern "C" {

extern int g_UnitVoicesPlayed;
void *memset(void *, int, int);
void List_ClearNoFail_0899EFF8(void *); void List_ClearNoFail_0899FA78(void *); void List_ClearNoFail_0899FE38(void *); void List_ClearNoFail_0899FEF8(void *);
void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F118(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F1D8(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F418(int *); void List_ClearNoFail_0899F478(int *); void List_ClearNoFail_0899F4D8(int *); void List_ClearNoFail_0899F538(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F718(int *); void List_ClearNoFail_0899F778(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F838(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *);
void BattleUnit_Reset(BattleUnit *s, int a)
{
    Vec3WA z;
    s->side = a;
    s->kind = -1;
    s->f20 = 0;
    s->f24 = 0x22;
    z.x = z.y = z.z = 0.0f;
    s->position = z;
    s->rotation = z;
    s->state = s->lastState = -1;
    s->frame = 0;
    s->moveStart = s->moveTarget = s->position;
    s->moveTime = 0;
    s->moveLength = 0;
    s->turnTarget = 0;
    s->turnMode = 0;
    s->fD0 = z;
    s->turnStep = 0.0f;
    s->fE4 = -1;
    List_ClearNoFail_0899EFF8(&s->pendingEntries);
    List_ClearNoFail_0899FA78(&s->messages);
    memset(&s->ailmentFlags, 0, 0xFE4);
    s->actionAtk = -1;
    s->fadeFlags = 0;
    s->fadeFrame = 0;
    s->fadeFrames = 0;
    s->totalDamage = s->f11C = 0;
    s->uses = 0;
    s->f128 = -1;
    s->savedPosition = z;
    s->positionSaved = 0;
    s->speed = 2.0f;
    s->frames = 10;
    s->f113C = s->held = 0;
    s->condFlags = 0;
    s->f1258 = s->f1144 = 0;
    s->propVisible = 0;
    List_ClearNoFail_0899FE38(&s->patterns);
    List_ClearNoFail_0899F058(&s->cameraEvents);
    List_ClearNoFail_0899F0B8(&s->events11DC);
    List_ClearNoFail_0899F118(&s->events11E0);
    List_ClearNoFail_0899F178(&s->events11E8);
    List_ClearNoFail_0899F1D8(&s->events11EC);
    List_ClearNoFail_0899F238(&s->effectEvents);
    List_ClearNoFail_0899F298(&s->events11F4);
    List_ClearNoFail_0899F2F8(&s->events11F8);
    List_ClearNoFail_0899F358(&s->events11FC);
    List_ClearNoFail_0899F3B8(&s->events1200);
    List_ClearNoFail_0899F418(&s->handEvents);
    List_ClearNoFail_0899F478((&s->weaponEvents));
    List_ClearNoFail_0899F4D8(&s->events120C);
    List_ClearNoFail_0899F538(&s->events1210);
    List_ClearNoFail_0899F598(&s->events1214);
    List_ClearNoFail_0899F5F8(&s->events1218);
    List_ClearNoFail_0899F658(&s->events121C);
    List_ClearNoFail_0899F6B8(&s->events1220);
    List_ClearNoFail_0899F718((&s->events1224));
    List_ClearNoFail_0899F778(&s->events1228);
    List_ClearNoFail_0899F7D8(&s->events122C);
    List_ClearNoFail_0899F838(&s->moveEvents);
    List_ClearNoFail_0899F898(&s->events1234);
    List_ClearNoFail_0899F8F8(&s->events1238);
    List_ClearNoFail_0899F958(&s->events123C);
    List_ClearNoFail_0899F9B8(&s->textEvents);
    List_ClearNoFail_0899FA18(&s->events1244);
    s->turnDamage = 0;
    s->ready = 0;
    s->f124C = 0;
    s->damageTotal = 0;
    s->hitFlags = 0;
    s->f12A0 = 0;
    s->active = 0;
    s->camBank = 0;
    List_ClearNoFail_0899FEF8(&s->effectHandles);
    g_UnitVoicesPlayed = 0;
}
}
