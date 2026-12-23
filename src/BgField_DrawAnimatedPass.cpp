#include "game/funcs.h"
#include "game/protos.h"
struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int BgField_DrawAnimatedParts(int);
extern "C" void BgField_DrawAnimatedPass(S1* p0){ int r0 = CharaRes_AllReady(); if (r0 == 0) { return; } if (p0->fC == 0) { return; } int r1 = Field_HasFlag(0x8000); if (r1 != 0) { return; } BgField_DrawAnimatedParts(0); return; }
