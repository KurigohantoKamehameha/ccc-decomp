#include "game/ref.h"
#include "game/addr.h"

struct O { char p[0x44]; int f44; }; extern REF(struct O) D_08AF1510[8]; void func_08977140(Addr);
void func_0897DEA4(void){ int i; for (i = 0; i < 8; i++) { if (D_08AF1510[i]) func_08977140(D_08AF1510[i]->f44); } }
