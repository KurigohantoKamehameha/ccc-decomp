#include "game/addr.h"

extern char D_08A25B18[];
extern int D_08AF2A78;
void* func_08987508(void){ D_08AF2A78 = (Addr)(&D_08A25B18); return (&D_08A25B18); }
