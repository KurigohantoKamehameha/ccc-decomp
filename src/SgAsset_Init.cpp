#include "game/sg.h"

extern "C" SgAsset* SgAsset_Init(SgAsset* p0){ p0->pakName = 0; p0->txbName = 0; p0->f8 = -1; p0->fC = 0x9; p0->step = 0; p0->bank = -1; p0->loaded = 0; return p0; }
