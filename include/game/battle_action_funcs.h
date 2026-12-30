#ifndef GAME_BATTLE_ACTION_FUNCS_H
#define GAME_BATTLE_ACTION_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int BattleAction_GetSkillSlot(int action);
int BattleAction_IsBreak(int action);
int BattleAction_IsGuard(int action);
int BattleAction_IsSkill(int action);
#ifdef __cplusplus
}
#endif

#endif
