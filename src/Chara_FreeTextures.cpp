#include "game/funcs.h"
#include "game/actor.h"
extern "C" int TexBank_Destroy(void *);
extern "C" void Chara_FreeTextures(Actor *actor)
{
    if (actor == 0) {
        return;
    }
    TexBank_Destroy(((char *)&actor->f4));
    Mem_Free((void *)(actor));
}
