#include "game/funcs.h"
#include "game/script.h"
struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; char pad35[0x1B]; int f50; };
extern "C" int ListLink_Remove(void*);
extern "C" void ScriptTask_Update(S1* p0){ if (!((p0->f50 & 0x8) != 0)) { Script_Update((Script *)((int)(((char*)p0 + 80))), 0x1); if (!((p0->f50 & 0x1) == 0)) { ListLink_Remove(((char*)p0 + 304)); p0->f34 = 0x1; } } return; }
