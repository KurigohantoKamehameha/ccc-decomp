#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int Surface_vtable;

void *Surface_Ctor(void *surface)
{
    (*(int **)((char *)surface + 0x44)) = &Surface_vtable;
    (*(float *)((char *)surface + 0)) = 0.0f;
    (*(float *)((char *)surface + 4)) = 0.0f;
    (*(float *)((char *)surface + 0x10)) = 1.0f;
    (*(float *)((char *)surface + 0x14)) = 1.0f;
    (*(int *)((char *)surface + 0x20)) = -1;
    (*(int *)((char *)surface + 0x24)) = 0;
    (*(int *)((char *)surface + 0x28)) = 0;
    (*(float *)((char *)surface + 0x30)) = 0.0f;
    (*(int *)((char *)surface + 0x34)) = 0;
    (*(int *)((char *)surface + 0x38)) = 0;
    (*(int *)((char *)surface + 0x3C)) = 0;
    (*(int *)((char *)surface + 0x40)) = 0;
    Surface_SetResource(surface, -1);
    return surface;
}

#ifdef __cplusplus
}
#endif
