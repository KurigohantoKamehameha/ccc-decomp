#include "game/funcs.h"
#include "game/protos.h"
struct S1;
struct S1 { char pad0[0xCD]; unsigned char fCD; char padCE[0x2]; int fD0; };
extern "C" char D_089BD5E0[1];
extern "C" int EffectSystem_Close(int);
extern "C" int EffectSystem_RemovePack(int);
extern "C" int PoemTask_SetState(void*, void*, int);
extern "C" int PoemTask_Unload(S1* p0){ Layout_Release(((char*)p0 + 80)); if (!(p0->fCD == 0)) { EffectSystem_Close(p0->fCD); } if (!(p0->fD0 == 0)) { EffectSystem_RemovePack(p0->fD0); File_Free(p0->fD0); p0->fD0 = 0; } TexBank_Free(0x18F); ResTable_Remove(0x41A); LayoutRes_Unload(0x410); int r7 = PoemTask_SetState(((char*)p0 + 176), (&D_089BD5E0), 0); return r7; }
