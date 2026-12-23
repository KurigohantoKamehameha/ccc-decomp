#include "game/save.h"
int Equip_IsSlot1Locked(int, int); void *Actor_FindByKind(int); void func_08827B4C(void *, void *, int, int, unsigned char);
int Equip_SetSlot1(int a, int b){ void *act; if (Equip_IsSlot1Locked(a, b)) return 0; g_Save.fCD2 = a; g_Save.fCD4 = b; act = Actor_FindByKind(0); if (act) func_08827B4C(act, (void *)1, a, b, (g_GameState.flags & 0x40) != 0); return 1; }
