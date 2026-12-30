#ifndef GAME_BATTLE_GLOBALS_H
#define GAME_BATTLE_GLOBALS_H

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_BattlePhase2Arg;
extern unsigned char g_BattleResumeRequested;
extern int g_BattleReturnFrames;
extern unsigned char g_BattleSuspendRequested;
extern int g_BattleSuspended;
extern unsigned char g_FoeSkill10Used;
extern int g_TickResultFrames;
extern char Battle_vtable[];
#ifdef __cplusplus
}
#endif

#endif
