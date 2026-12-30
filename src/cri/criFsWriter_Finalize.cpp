#include "game/unsized.h"
extern "C" int D_08AF2544;
extern "C" char D_08A248BC[UNSIZED];
extern "C" int func_089848EC(int, void*);
extern "C" int func_08980908(void);
extern "C" int func_08984340();
extern "C" int criFsWriter_Finalize(void){ if (D_08AF2544 == 0) { func_089848EC(0, (&D_08A248BC)); return -1; } func_08980908(); func_08984340(); D_08AF2544 = 0; return (0 + 0); }
