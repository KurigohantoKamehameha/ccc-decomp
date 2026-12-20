#include "game/layout.h"
Layout;

extern "C" int memset(int, int, int);
extern "C" void Layout_ResetParts(Layout* p0){ if (p0->f20 == 0) { return; } memset(p0->f20, -1, (p0->f24 << 3)); return; }
