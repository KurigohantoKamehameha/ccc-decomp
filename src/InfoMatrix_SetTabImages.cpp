#include "game/funcs.h"
#include "game/protos.h"
struct S1;
struct S2;
struct S3;
struct S1 { char pad0[0x1304]; int f1304; };
struct S2 { int f0[1]; };
struct S3 { int f0[1]; };
extern "C" S2 D_089B69C0;
extern "C" int D_08A28AA0;
extern "C" S3 D_089B69DC;
extern "C" int D_08A28AA4;
extern "C" void InfoMatrix_SetTabImages(S1* p0){ if (!(p0->f1304 < 0)) { if (!((p0->f1304 < 4) == 0)) { Layout_SetPartNamed(((char*)p0 + 176), D_08A28AA0, D_089B69C0.f0[p0->f1304]); Layout_SetPartNamed(((char*)p0 + 176), D_08A28AA4, D_089B69DC.f0[p0->f1304]); } } return; }
