#include "game/funcs.h"
struct S1;
struct S1 { char pad0[0x70]; int f70; char pad74[0x14]; int f88; };
extern "C" void func_08967DF8(S1* p0){ if (!(p0->f70 == -1)) { Script_PrepareSub(((char*)p0 + 128), p0->f70); Script_RunAt(((char*)p0 + 128), (unsigned int *)(p0->f88)); } return; }
