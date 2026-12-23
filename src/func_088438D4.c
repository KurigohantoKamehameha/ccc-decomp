#include "game/battle.h"
#include "game/script.h"

typedef struct Camera Camera;
typedef struct {
    unsigned int flags;
    char pad04[0x140];
    unsigned char alpha;
} Display;

typedef struct {
    char pad00[0x3F0];
    Display display;
} BattleOwner;

extern Camera *g_Camera;
extern int *D_08A286B8;
extern int Script_Update(Script *, int);
extern void GameCamera_HaltShake(Camera *);
extern int func_0883CD00(void);
extern void func_08840D88(BattleUnit *);
extern void func_08841760(BattleUnit *, int);
extern void func_0884294C(BattleUnit *);
extern void func_088448AC(BattleUnit *, int);
extern void func_088673F8(BattleUnit *, int, int, int);
extern void func_088699D4(BattleUnit *, int, int);
extern void func_0886A2D0(BattleUnit *, int, int, int);
extern void func_0886A5C0(BattleUnit *, int, int, int);
extern void func_0886AE1C(BattleUnit *, int, int, int, float, float, float);
extern void List_ClearNoFail_0899EFF8(int *);
extern void List_ClearNoFail_0899F058(int *);
extern void List_ClearNoFail_0899F0B8(int *);
extern void List_ClearNoFail_0899F118(int *);
extern void List_ClearNoFail_0899F178(int *);
extern void List_ClearNoFail_0899F1D8(int *);
extern void List_ClearNoFail_0899F238(int *);
extern void List_ClearNoFail_0899F298(int *);
extern void List_ClearNoFail_0899F2F8(int *);
extern void List_ClearNoFail_0899F358(int *);
extern void List_ClearNoFail_0899F3B8(int *);
extern void List_ClearNoFail_0899F418(int *);
extern void List_ClearNoFail_0899F478(int *);
extern void List_ClearNoFail_0899F4D8(int *);
extern void List_ClearNoFail_0899F538(int *);
extern void List_ClearNoFail_0899F598(int *);
extern void List_ClearNoFail_0899F5F8(int *);
extern void List_ClearNoFail_0899F658(int *);
extern void List_ClearNoFail_0899F6B8(int *);
extern void List_ClearNoFail_0899F718(int *);
extern void List_ClearNoFail_0899F778(int *);
extern void List_ClearNoFail_0899F7D8(int *);
extern void List_ClearNoFail_0899F838(int *);
extern void List_ClearNoFail_0899F898(int *);
extern void List_ClearNoFail_0899F8F8(int *);
extern void List_ClearNoFail_0899F958(int *);
extern void List_ClearNoFail_0899F9B8(int *);
extern void List_ClearNoFail_0899FA18(int *);
extern void List_ClearNoFail_0899FA78(int *);

void func_088438D4(BattleUnit *action)
{
    func_08840D88(action);
    List_ClearNoFail_0899EFF8(&action->pendingEntries);
    List_ClearNoFail_0899FA78(&action->messages);
    List_ClearNoFail_0899F058(&action->cameraEvents);
    List_ClearNoFail_0899F0B8(&action->events11DC);
    List_ClearNoFail_0899F118(&action->events11E0);
    List_ClearNoFail_0899F178(&action->events11E8);
    List_ClearNoFail_0899F1D8(&action->events11EC);
    List_ClearNoFail_0899F238(&action->effectEvents);
    List_ClearNoFail_0899F298(&action->events11F4);
    List_ClearNoFail_0899F2F8(&action->events11F8);
    List_ClearNoFail_0899F358(&action->events11FC);
    List_ClearNoFail_0899F3B8(&action->events1200);
    List_ClearNoFail_0899F418(&action->handEvents);
    List_ClearNoFail_0899F478(&action->weaponEvents);
    List_ClearNoFail_0899F4D8(&action->events120C);
    List_ClearNoFail_0899F538(&action->events1210);
    List_ClearNoFail_0899F598(&action->events1214);
    List_ClearNoFail_0899F5F8(&action->events1218);
    List_ClearNoFail_0899F658(&action->events121C);
    List_ClearNoFail_0899F6B8(&action->events1220);
    List_ClearNoFail_0899F718(&action->events1224);
    List_ClearNoFail_0899F778(&action->events1228);
    List_ClearNoFail_0899F7D8(&action->events122C);
    List_ClearNoFail_0899F838(&action->moveEvents);
    List_ClearNoFail_0899F898(&action->events1234);
    List_ClearNoFail_0899F8F8(&action->events1238);
    List_ClearNoFail_0899F958(&action->events123C);
    List_ClearNoFail_0899F9B8(&action->textEvents);
    List_ClearNoFail_0899FA18(&action->events1244);
    func_0884294C(action);
    GameCamera_HaltShake(g_Camera);
    func_088673F8(action, 1, 0, 0);
    func_088673F8(action, 1, 1, 0);

    Battle *battle = Battle_Get();
    if (battle) {
        battle->f348 &= ~1;
    }
    func_088448AC(action, 1);
    if (func_0883CD00() == 3) {
        func_088699D4(action, -1, 0);
    }

    D_08A286B8[1] = D_08A286B8[0] = -1;

    func_0886A2D0(action, 0, 0, 0);
    func_0886A2D0(action, 0, 1, 0);
    func_0886A5C0(action, 1, 0, 0);
    Display *display = &((BattleOwner *)action->actor)->display;
    action->f110 = 0;
    display->alpha = 0xFF;
    display->flags |= 0x40;
    func_0886AE1C(action, 1, 0, 0, 0.0f, 0.0f, 0.0f);
    func_08841760(action, 0);
    Script_Update(action->script, 1);
}
