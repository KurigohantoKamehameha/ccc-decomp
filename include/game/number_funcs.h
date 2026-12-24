#ifndef GAME_NUMBER_FUNCS_H
#define GAME_NUMBER_FUNCS_H

struct Vec2A;

extern "C" {
void Number_CountDigits(int a);
bool Number_Create(void);
void *Number_Ctor(void *p);
void Number_Delete(void);
void Number_Draw(void *pos, int value, int width, unsigned int align, int color, int layer, int prio);
void Number_DrawEx(int *dig0, Vec2A *size, Vec2A *pos, int val, int width, int align, int col, int layer, int prio, bool pad, int col2);
void Number_Dtor(void *p, int flag);
void Number_StaticInit(void);
void Number_Trap(void);
}

#endif
