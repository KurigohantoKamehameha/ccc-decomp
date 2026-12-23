#include "game/motion.h"

struct K { int a, b, c, d, e; float f14; };

extern "C" K* File_Load(void*, int, int, int, int, int);
extern "C" void Motion_Relocate(Motion*);
extern "C" void Motion_LoadFileMode4(Motion* r, void* src){ r->data = File_Load(src, 4, 0, -1, 0, 0); Motion_Relocate(r); }
