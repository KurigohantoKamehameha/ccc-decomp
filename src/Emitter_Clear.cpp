#include "game/emitter_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/vfpu_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Emitter_Clear(Emitter *emitter)
{
    sceVfpuMemset((unsigned char *)emitter, 0, 0xFC);
    (*(short *)((char *)emitter + 0xD8)) = -1;
    (*(short *)((char *)emitter + 0xDA)) = -1;
    (*(int *)((char *)emitter + 0xAC)) = 2;
    (*(int *)((char *)emitter + 0xF4)) = 1;
    (*(int *)((char *)emitter + 0xF8)) = 1;
    ParticleList_Init((ParticleList *)(void *)((signed char *)emitter + 0xE0));
}

#ifdef __cplusplus
}
#endif
