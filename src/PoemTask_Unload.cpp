#include "game/funcs.h"
#include "game/protos.h"
#include "game/poem_task.h"
extern "C" char D_089BD5E0[1];
extern "C" int EffectSystem_Close(int);
extern "C" int EffectSystem_RemovePack(int);
extern "C" int PoemTask_SetState(void *, void *, int);

extern "C" int PoemTask_Unload(PoemTask *poemTask)
{
    Layout_Release(((char *)poemTask + 80));
    if (!(poemTask->ownsEffects == 0)) {
        EffectSystem_Close(poemTask->ownsEffects);
    }
    if (!(poemTask->effectPack == 0)) {
        EffectSystem_RemovePack(poemTask->effectPack);
        File_Free(poemTask->effectPack);
        poemTask->effectPack = 0;
    }
    TexBank_Free(0x18F);
    ResTable_Remove(0x41A);
    LayoutRes_Unload(0x410);
    int r7 = PoemTask_SetState(((char *)poemTask + 176), (&D_089BD5E0), 0);
    return r7;
}
