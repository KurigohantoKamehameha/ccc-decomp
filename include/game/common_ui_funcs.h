#ifndef GAME_COMMON_UI_FUNCS_H
#define GAME_COMMON_UI_FUNCS_H

#include "game/bool.h"
#ifdef __cplusplus
extern "C" {
#endif
int CommonUi_GetMotionPak(int i);
void CommonUi_Load(void);
void CommonUi_ShowNoise(bool shows);
#ifdef __cplusplus
}
#endif

#endif
