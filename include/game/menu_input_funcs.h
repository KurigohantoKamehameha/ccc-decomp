#ifndef GAME_MENU_INPUT_FUNCS_H
#define GAME_MENU_INPUT_FUNCS_H

typedef struct Selection Selection;

#ifdef __cplusplus
extern "C" {
#endif
bool MenuInput_IsCirclePressed(int se);
int MenuInput_IsCrossPressed(int playSound);
int MenuInput_IsDownPressed(int playSe);
unsigned char MenuInput_IsDownRepeat(unsigned char flag);
int MenuInput_IsLHeld(void);
int MenuInput_IsLPressed(int playSe);
int MenuInput_IsLeftPressed(int playSe);
unsigned char MenuInput_IsLeftRepeat(unsigned char flag);
int MenuInput_IsLeftRightPressed(int repeat);
unsigned char MenuInput_IsLeftRightShoulderPressed(unsigned char param_1);
int MenuInput_IsRHeld(void);
int MenuInput_IsRPressed(int playSe);
int MenuInput_IsRightPressed(int playSe);
unsigned char MenuInput_IsRightRepeat(unsigned char flag);
int MenuInput_IsSelectPressed(int playSound);
int MenuInput_IsSquarePressed(int playSound);
int MenuInput_IsTrianglePressed(int playSound);
int MenuInput_IsUpDownPressed(void);
int MenuInput_IsUpPressed(int playSe);
unsigned char MenuInput_IsUpRepeat(unsigned char flag);
int MenuInput_ScrollList(int *top, int *cursor, int count, int rows);
int MenuInput_SelectLeftRight(int *cur, int max, int min, unsigned char wrap, unsigned char sound);
int MenuInput_SelectLeftRightRepeat(int *cur, int max, int min, unsigned char sound);
int MenuInput_SelectLeftRightShoulder(int *cur, int max, int min, unsigned char wrap, unsigned char sound);
int MenuInput_SelectUpDown(int *cur, int max, int min, unsigned char wrap);
int MenuInput_SelectUpDownWrap(Selection *position, int max, int min);
#ifdef __cplusplus
}
#endif

#endif
