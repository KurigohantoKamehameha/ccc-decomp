#include "game/chara_pack_entry.h"

extern "C" int Mem_Free(CharaPackInfo*, int);
extern "C" void CharaPackEntry_Dtor(CharaPackInfo* p0, int p1){ if (p0 == 0) { return; } p0->ready = 0; p0->positionDirty = 0; p0->rotationDirty = 0; if ((p1 & 0x1) == 0) { return; } Mem_Free(p0, (p1 & 0x1)); return; }
