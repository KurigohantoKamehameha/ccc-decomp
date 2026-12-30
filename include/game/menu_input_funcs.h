#ifndef GAME_MENU_INPUT_FUNCS_H
#define GAME_MENU_INPUT_FUNCS_H

#include "game/bool.h"

typedef struct Selection Selection;

#ifdef __cplusplus
extern "C" {
#endif
bool MenuInput_IsCirclePressed(int se);
bool MenuInput_IsCrossPressed(bool playSe);
bool MenuInput_IsDownPressed(bool playSe);
bool MenuInput_IsDownRepeat(bool playSe);
bool MenuInput_IsLHeld(void);
bool MenuInput_IsLPressed(bool playSe);
bool MenuInput_IsLeftPressed(bool playSe);
bool MenuInput_IsLeftRepeat(bool playSe);
bool MenuInput_IsLeftRightPressed(bool playSe);
bool MenuInput_IsLeftRightShoulderPressed(bool playSe);
bool MenuInput_IsRHeld(void);
bool MenuInput_IsRPressed(bool playSe);
bool MenuInput_IsRightPressed(bool playSe);
bool MenuInput_IsRightRepeat(bool playSe);
bool MenuInput_IsSelectPressed(bool playSe);
bool MenuInput_IsSquarePressed(bool playSe);
bool MenuInput_IsTrianglePressed(bool playSe);
bool MenuInput_IsUpDownPressed(void);
bool MenuInput_IsUpPressed(bool playSe);
bool MenuInput_IsUpRepeat(bool playSe);
int MenuInput_ScrollList(int *top, int *cursor, int count, int rows);
int MenuInput_SelectLeftRight(int *value, int max, int min, bool wrap, bool playSe);
int MenuInput_SelectLeftRightRepeat(int *value, int max, int min, bool playSe);
int MenuInput_SelectLeftRightShoulder(int *value, int max, int min, bool wrap, bool playSe);
int MenuInput_SelectUpDown(int *value, int max, int min, bool wrap);
int MenuInput_SelectUpDownWrap(Selection *position, int max, int min);
#ifdef __cplusplus
}
#endif

#endif
