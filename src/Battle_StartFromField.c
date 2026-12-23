#include "game/funcs.h"
#include "game/protos.h"
typedef struct S140 {
    int f0[0x23];
} S140;
void Field_StartBattle(int, int, int, int);
void BattleStart_SetFlags(int);
void BattleStart_SetParam(int);
void Field_GetBattleParam(S140 *);
void func_0884C75C(S140 *);
void Battle_StartFromField(int a0, int a1, int a2, int a3, int a4, int a5) {
    S140 b; S140 a;
    Field_StartBattle(a0, a1, a2, a3);
    BattleStart_SetFlags(a4);
    BattleStart_SetParam(a5);
    GameState_Set(0);
    Field_GetBattleParam(&a);
    b = a;
    func_0884C75C(&b);
}
