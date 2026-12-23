#include "game/save.h"
int Equip_IsSlot0Locked(int, int); void *Actor_FindByKind(int); void func_08827B4C(void *, void *, int, int, unsigned char);
int Equip_SetSlot0(int a, int b){ void *act; if (Equip_IsSlot0Locked(a, b)) return 0; g_Save.fCCE = a; g_Save.fCD0 = b; act = Actor_FindByKind(0); if (act) func_08827B4C(act, 0, a, b, (g_GameState.flags & 0x40) != 0); return 1; }
