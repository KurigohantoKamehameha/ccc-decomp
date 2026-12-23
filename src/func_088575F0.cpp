#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
struct S1;
struct S1 { char pad0[0x748]; int f748; };
extern "C" int Layout_Update(void *);
extern "C" int func_088575F0(S1* p0){ p0->f748 = 0x1; Layout_PlayMotion(((char*)p0 + 480), 0x1, 0x1, 0); int r1 = Layout_Update(((char*)p0 + 480)); return r1; }
