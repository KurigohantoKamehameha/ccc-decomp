#include "game/addr.h"
extern volatile int D_08AF254C, D_08AF2548; void func_08984CA0(Addr);
int func_08980908(void){ D_08AF254C = 0; if (D_08AF2548 != 0) { func_08984CA0(D_08AF2548); D_08AF2548 = 0; } return 0; }
