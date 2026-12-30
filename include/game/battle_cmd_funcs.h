#ifndef GAME_BATTLE_CMD_FUNCS_H
#define GAME_BATTLE_CMD_FUNCS_H

typedef struct BattleHud BattleHud;

// 0x15 to 0x1F are the skill slots.
enum BattleCmd {
    BATTLE_CMD_NONE = 0,
    BATTLE_CMD_ATTACK = 1,
    BATTLE_CMD_BREAK = 2,
    BATTLE_CMD_GUARD = 3,
    BATTLE_CMD_HOUGU = 0x20
};

#ifdef __cplusplus
extern "C" {
#endif
void BattleCmd_ChangeByInput(int *st, BattleHud *battleHud);
int BattleCmd_FromSkillSlot(int slot);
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
int BattleCmd_ReadInput(int *out, BattleHud *hud);
#ifdef __cplusplus
}
#endif

#endif
