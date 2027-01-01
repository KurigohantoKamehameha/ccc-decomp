#include "game/addr.h"
extern char D_08AF27B0[1];
extern char D_08A25458[1];
int func_08984B14(int);
int func_089844F0(int, int, int);
int func_08984554(int, int, void*);
int func_0898494C(int, int, int, int, int);
int func_08984A78(int p0, int p1, int p2){ int r0 = func_08984B14((p2 + 0)); func_089844F0((Addr)((&D_08AF27B0) + 0), 256, ((p1 + 0) + 0)); func_08984554((Addr)((&D_08AF27B0) + 0), 256, (&D_08A25458)); func_08984554((Addr)((&D_08AF27B0) + 0), 256, (void*)AS_POINTER(((r0 + 0) + 0))); int r4 = func_0898494C(((p0 + 0) + 0), (Addr)((&D_08AF27B0) + 0), (0 + 0), (0 + 0), (0 + 0)); return r4; }
