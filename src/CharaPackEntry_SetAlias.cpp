#include "game/chara_pack_entry.h"

extern "C" int strcpy(void*, int);
extern "C" void CharaPackEntry_SetAlias(CharaPackInfo* p0, int p1){ strcpy(((char*)p0 + 40), p1); if (!(p0->obj == 0)) { strcpy(((char*)p0->obj + 2448), (int)((char*)p0 + 40)); } return; }
