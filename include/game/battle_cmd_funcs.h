#ifndef GAME_BATTLE_CMD_FUNCS_H
#define GAME_BATTLE_CMD_FUNCS_H

typedef struct BattleCmdView BattleCmdView;
typedef struct BattleHud BattleHud;

#ifdef __cplusplus
extern "C" {
#endif
void BattleCmd_ChangeByInput(int *st, BattleHud *battleHud);
void *BattleCmd_FromSkillSlot(void *sArg);
unsigned int BattleCmd_GetHitKind(int param_1);
int BattleCmd_GetMatchup(int a, int b);
int BattleCmd_GetSkillSlot(int p0);
int BattleCmd_IsAttack(int p0);
int BattleCmd_IsBreak(int p0);
int BattleCmd_IsGuard(int p0);
int BattleCmd_IsHougu(int p0);
int BattleCmd_IsNone(int p0);
unsigned char BattleCmd_IsPressed(int k);
int BattleCmd_IsRandom(int p0);
int BattleCmd_IsRandomAfterPrev(int p0);
int BattleCmd_IsReadEven(int p0);
int BattleCmd_IsReadWin(int p0);
int BattleCmd_IsReadWinOrLose(int p0);
int BattleCmd_IsSkill(int p0);
unsigned int BattleCmd_MatchesFilter(int param_1, int param_2);
int BattleCmd_PickRandom(int any, int skip);
int BattleCmd_ReadInput(int *out, BattleCmdView *s);
#ifdef __cplusplus
}
#endif

#endif
