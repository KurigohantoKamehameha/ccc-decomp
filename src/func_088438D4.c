#include "game/battle.h"
#include "game/script.h"

typedef struct Camera Camera;
typedef struct BattleListNode BattleListNode;

typedef struct {
    BattleListNode *head;
} BattleList;

typedef struct {
    unsigned int flags;
    char pad04[0x140];
    unsigned char alpha;
} Display;

typedef struct {
    char pad00[0x3F0];
    Display display;
} BattleOwner;

typedef struct {
    BattleOwner *owner;
    char pad04[0xE4];
    BattleList listE8;
    char padEC[0x24];
    int f110;
    char pad114[0x1014];
    Script *script;
    char pad112C[0xAC];
    BattleList lists[34];
} BattleAction;

extern Camera *D_08A27468;
extern int *D_08A286B8;
extern int Script_Update(Script *, int);
extern void func_0882DF44(Camera *);
extern int func_0883CD00(void);
extern void func_08840D88(BattleAction *);
extern void func_08841760(BattleAction *, int);
extern void func_0884294C(BattleAction *);
extern void func_088448AC(BattleAction *, int);
extern void func_088673F8(BattleAction *, int, int, int);
extern void func_088699D4(BattleAction *, int, int);
extern void func_0886A2D0(BattleAction *, int, int, int);
extern void func_0886A5C0(BattleAction *, int, int, int);
extern void func_0886AE1C(BattleAction *, int, int, int, float, float, float);
extern void List_ClearNoFail_0899EFF8(BattleList *);
extern void List_ClearNoFail_0899F058(BattleList *);
extern void List_ClearNoFail_0899F0B8(BattleList *);
extern void List_ClearNoFail_0899F118(BattleList *);
extern void List_ClearNoFail_0899F178(BattleList *);
extern void List_ClearNoFail_0899F1D8(BattleList *);
extern void List_ClearNoFail_0899F238(BattleList *);
extern void List_ClearNoFail_0899F298(BattleList *);
extern void List_ClearNoFail_0899F2F8(BattleList *);
extern void List_ClearNoFail_0899F358(BattleList *);
extern void List_ClearNoFail_0899F3B8(BattleList *);
extern void List_ClearNoFail_0899F418(BattleList *);
extern void List_ClearNoFail_0899F478(BattleList *);
extern void List_ClearNoFail_0899F4D8(BattleList *);
extern void List_ClearNoFail_0899F538(BattleList *);
extern void List_ClearNoFail_0899F598(BattleList *);
extern void List_ClearNoFail_0899F5F8(BattleList *);
extern void List_ClearNoFail_0899F658(BattleList *);
extern void List_ClearNoFail_0899F6B8(BattleList *);
extern void List_ClearNoFail_0899F718(BattleList *);
extern void List_ClearNoFail_0899F778(BattleList *);
extern void List_ClearNoFail_0899F7D8(BattleList *);
extern void List_ClearNoFail_0899F838(BattleList *);
extern void List_ClearNoFail_0899F898(BattleList *);
extern void List_ClearNoFail_0899F8F8(BattleList *);
extern void List_ClearNoFail_0899F958(BattleList *);
extern void List_ClearNoFail_0899F9B8(BattleList *);
extern void List_ClearNoFail_0899FA18(BattleList *);
extern void List_ClearNoFail_0899FA78(BattleList *);

void func_088438D4(BattleAction *action)
{
    func_08840D88(action);
    List_ClearNoFail_0899EFF8(&action->listE8);
    List_ClearNoFail_0899FA78(&action->lists[33]);
    List_ClearNoFail_0899F058(&action->lists[0]);
    List_ClearNoFail_0899F0B8(&action->lists[1]);
    List_ClearNoFail_0899F118(&action->lists[2]);
    List_ClearNoFail_0899F178(&action->lists[4]);
    List_ClearNoFail_0899F1D8(&action->lists[5]);
    List_ClearNoFail_0899F238(&action->lists[6]);
    List_ClearNoFail_0899F298(&action->lists[7]);
    List_ClearNoFail_0899F2F8(&action->lists[8]);
    List_ClearNoFail_0899F358(&action->lists[9]);
    List_ClearNoFail_0899F3B8(&action->lists[10]);
    List_ClearNoFail_0899F418(&action->lists[11]);
    List_ClearNoFail_0899F478(&action->lists[12]);
    List_ClearNoFail_0899F4D8(&action->lists[13]);
    List_ClearNoFail_0899F538(&action->lists[14]);
    List_ClearNoFail_0899F598(&action->lists[15]);
    List_ClearNoFail_0899F5F8(&action->lists[16]);
    List_ClearNoFail_0899F658(&action->lists[17]);
    List_ClearNoFail_0899F6B8(&action->lists[18]);
    List_ClearNoFail_0899F718(&action->lists[19]);
    List_ClearNoFail_0899F778(&action->lists[20]);
    List_ClearNoFail_0899F7D8(&action->lists[21]);
    List_ClearNoFail_0899F838(&action->lists[22]);
    List_ClearNoFail_0899F898(&action->lists[23]);
    List_ClearNoFail_0899F8F8(&action->lists[24]);
    List_ClearNoFail_0899F958(&action->lists[25]);
    List_ClearNoFail_0899F9B8(&action->lists[26]);
    List_ClearNoFail_0899FA18(&action->lists[27]);
    func_0884294C(action);
    func_0882DF44(D_08A27468);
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
    Display *display = &action->owner->display;
    action->f110 = 0;
    display->alpha = 0xFF;
    display->flags |= 0x40;
    func_0886AE1C(action, 1, 0, 0, 0.0f, 0.0f, 0.0f);
    func_08841760(action, 0);
    Script_Update(action->script, 1);
}
