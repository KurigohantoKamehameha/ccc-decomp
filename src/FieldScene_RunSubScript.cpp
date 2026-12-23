#include "game/funcs.h"
#include "game/script.h"
struct S1;
struct S1 { char pad0[0x70]; int f70; char pad74[0x14]; int f88; };
extern "C" void FieldScene_RunSubScript(S1* p0){ if (!(p0->f70 == -1)) { Script_PrepareSub((Script *)(((char*)p0 + 128)), p0->f70); Script_RunAt((Script *)(((char*)p0 + 128)), (int *)((unsigned int *)(p0->f88))); } return; }
