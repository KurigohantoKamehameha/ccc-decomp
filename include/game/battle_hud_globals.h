#ifndef GAME_BATTLE_HUD_GLOBALS_H
#define GAME_BATTLE_HUD_GLOBALS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_BattleHelpImage;
extern int g_BattleHelpMode;
extern int g_BattleHelpSide;
extern char g_BattleHelpText[];
extern int g_BattleHelpValue;
extern unsigned char g_BattleHelpVisible;
extern int g_BattleHudCmdParts[5];
extern unsigned char g_ResultHasMoney;
extern REF(const char) g_ResultPartNames[36];
extern int g_ResultParts[36];
extern int g_ResultPhase;
extern int g_ResultSe;
extern unsigned char g_SupportOpenHeld;
#ifdef __cplusplus
}
#endif

#endif
