#include "game/funcs.h"
#include "game/actor.h"
extern "C" int TexBank_Destroy(void *);
extern "C" void Chara_FreeTextures(Actor *p0){ if (p0 == 0) { return; } TexBank_Destroy(((char *)&p0->f4)); Mem_Free((void *)(p0)); return; }
