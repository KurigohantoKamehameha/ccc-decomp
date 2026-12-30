#ifndef GAME_NUMBER_FUNCS_H
#define GAME_NUMBER_FUNCS_H

#include "game/bool.h"

typedef struct Vec2A Vec2A;

#ifdef __cplusplus
extern "C" {
#endif
int Number_CountDigits(int a);
void *Number_Ctor(void *p);
void Number_Delete(void);
void Number_Draw(void *pos, int value, int width, unsigned int align, int color, int layer, int priority);
void Number_Dtor(void *p, int flag);
void Number_StaticInit(void);
void Number_Trap(void);
#ifdef __cplusplus
bool Number_Create(void);
void Number_DrawEx(int *dig0, Vec2A *size, Vec2A *pos, int val, int width, int align, int col, int layer, int prio, bool pad, int col2);
}
#endif

#endif
