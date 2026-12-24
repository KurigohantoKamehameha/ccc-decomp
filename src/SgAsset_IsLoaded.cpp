#include "game/sg.h"

extern "C" int TexBank_Get(int, int);
extern "C" int SgAsset_IsLoaded(SgAsset* p0){ if (!(p0->bank >= 0)) { return ((unsigned int)p0->f8 < 1); } int r0 = TexBank_Get(p0->bank, p0->bank); return (r0 != 0); }
