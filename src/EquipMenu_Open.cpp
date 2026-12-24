#include "game/funcs.h"
struct T { char b[2832]; };
extern "C" struct T *g_EquipMenu;
extern "C" void EquipMenu_Ctor(struct T *, int, int);
extern "C" bool EquipMenu_Open(int a, int b){ if (!g_EquipMenu) { struct T *r = 0; struct T *p = (struct T *)Mem_New(2832); if (p) { EquipMenu_Ctor(p, a, b); r = p; } g_EquipMenu = r; } return g_EquipMenu != 0; }
