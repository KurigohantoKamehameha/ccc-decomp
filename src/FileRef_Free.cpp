#include "game/funcs.h"
struct S1;
struct S1 { int f0; };
extern "C" int FileRef_Free(S1* p0){ int r0 = File_Free(p0->f0); p0->f0 = 0; return r0; }
