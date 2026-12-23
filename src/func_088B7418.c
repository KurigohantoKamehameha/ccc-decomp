#include "game/vec.h"

extern int D_08A29360;
void func_088B7278(int, int, struct Vec4 *); void func_088B75CC(int, int, int);
void func_088B7418(int a, int b){ struct Vec4 v; v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; func_088B7278(a, b, &v); func_088B75CC(a, b, D_08A29360); }
