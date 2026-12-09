#include "game/save.h"
int func_088BC5E8(int, int); void *Actor_FindByKind(int); void func_08827B4C(void *, void *, int, int, unsigned char);
int func_088BC2AC(int a, int b){ void *act; if (func_088BC5E8(a, b)) return 0; g_Save.fCD2 = a; g_Save.fCD4 = b; act = Actor_FindByKind(0); if (act) func_08827B4C(act, (void *)1, a, b, (g_GameState.flags & 0x40) != 0); return 1; }
