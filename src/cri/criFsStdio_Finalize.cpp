#include "game/unsized.h"
extern "C" int D_08AF2538;
extern "C" char D_08A243F0[UNSIZED];
extern "C" int func_089848EC(int, void*);
extern "C" int func_0897F290(void);
extern "C" int criFsStdio_Finalize(void){ if (D_08AF2538 == 0) { func_089848EC(0, (&D_08A243F0)); return -1; } func_0897F290(); D_08AF2538 = 0; return (0 + 0); }
