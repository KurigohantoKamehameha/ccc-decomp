#include "game/addr.h"
extern int D_08A2B668;
void func_08973F74(void){ if (D_08A2B668 == -1) { D_08A2B668 = 1; return; } D_08A2B668 = (Addr)((char*)AS_POINTER(D_08A2B668) + 1); return; }
