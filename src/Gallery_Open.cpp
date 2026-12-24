#include "game/funcs.h"
struct T { char b[0x1E0]; };
extern "C" struct T *g_Gallery;
extern "C" void Gallery_Ctor(struct T *);
extern "C" bool Gallery_Open(void){ if (!g_Gallery) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x1E0); if (p) { Gallery_Ctor(p); r = p; } g_Gallery = r; } return g_Gallery != 0; }
