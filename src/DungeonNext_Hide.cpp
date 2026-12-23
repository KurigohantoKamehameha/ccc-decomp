#include "game/layout.h"

struct S1;
struct S1 { char pad0[0xC4]; unsigned char fC4; };
extern "C" int Layout_PlayMotion(void *, int, int, int);
extern "C" int DungeonNext_Hide(S1* p0){ int r0 = Layout_PlayMotion(((char*)p0 + 80), 0x13, 0x1, 0); p0->fC4 = 0; return r0; }
