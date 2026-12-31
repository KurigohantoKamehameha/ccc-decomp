#ifndef GAME_BATTLE_CMD_FUNCS_H
#define GAME_BATTLE_CMD_FUNCS_H

#include "game/addr.h"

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
int BattleCmd_GetHitKind(int cmd);
int BattleCmd_GetMatchup(int cmd, int matchup);
int BattleCmd_GetSkillSlot(int cmd);
int BattleCmd_IsAttack(Addr cmd);
int BattleCmd_IsBreak(Addr cmd);
int BattleCmd_IsGuard(Addr cmd);
int BattleCmd_IsHougu(int cmd);
int BattleCmd_IsNone(int cmd);
unsigned char BattleCmd_IsPressed(int cmd);
int BattleCmd_IsRandom(int cmd);
int BattleCmd_IsRandomAfterPrev(int cmd);
int BattleCmd_IsReadEven(int cmd);
int BattleCmd_IsReadWin(int cmd);
int BattleCmd_IsReadWinOrLose(int cmd);
int BattleCmd_IsSkill(Addr cmd);
int BattleCmd_MatchesFilter(int filter, int cmd);
int BattleCmd_PickRandom(int any, int skip);
int BattleCmd_ReadInput(int *out, BattleHud *hud);
#ifdef __cplusplus
}
#endif

#endif
