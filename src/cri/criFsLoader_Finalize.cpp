#include "game/unsized.h"
extern "C" int D_08AF14D8;
extern "C" char D_08A23884[UNSIZED];
extern "C" int func_089848EC(int, void*);
extern "C" int func_0897A9A4(void);
extern "C" int func_08984340();
extern "C" int criFsLoader_Finalize(void){ if (D_08AF14D8 == 0) { func_089848EC(0, (&D_08A23884)); return -1; } func_0897A9A4(); func_08984340(); D_08AF14D8 = 0; return (0 + 0); }
