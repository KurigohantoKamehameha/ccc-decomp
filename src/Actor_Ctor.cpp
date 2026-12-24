#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"

#ifdef __cplusplus
extern "C" {
#endif
void * ActorTextures_Ctor(void *);
void Actor_Reset(void *);
void * CharaAnimPaks_Ctor(void *);
void * LookAt_Ctor(void *);
void * ActorCallback_Ctor(void *);
void * CharaRotationList_Ctor(void *);
void * PaletteAnim_Ctor(void *);
void * Model_Ctor(void *);
int __vec_new(int, int, int, int);
void * ActorRef_Ctor(void *);
extern int Actor_vtable;

void *Actor_Ctor(void *actor)
{
    (*(int **)((char *)actor + 0x1C04)) = &Actor_vtable;
    (*(int *)((char *)actor + 0xE8)) = 0;
    (*(int *)((char *)actor + 0xEC)) = 0;
    (*(int *)((char *)actor + 0xF0)) = 0;
    (*(int *)((char *)actor + 0xF4)) = -1;
    (*(int *)((char *)actor + 0xF8)) = 0;
    (*(int *)((char *)actor + 0xFC)) = 0;
    Script_Init((Script *)(((void *)((signed char *)actor + 0x100))));
    Script_Init((Script *)(((void *)((signed char *)actor + 0x260))));
    Model_Ctor(((void *)((signed char *)actor + 0x3F0)));
    CharaRotationList_Ctor(((void *)((signed char *)actor + 0x620)));
    LookAt_Ctor(((void *)((signed char *)actor + 0x630)));
    ActorCallback_Ctor(((void *)((signed char *)actor + 0x8C0)));
    CharaAnimPaks_Ctor(((void *)((signed char *)actor + 0x8D0)));
    (*(int *)((char *)actor + 0x90C)) = 0;
    ActorTextures_Ctor(((void *)((signed char *)actor + 0x9A4)));
    ActorTextures_Ctor(((void *)((signed char *)actor + 0x9C4)));
    ActorTextures_Ctor(((void *)((signed char *)actor + 0x9E8)));
    (*(int *)((char *)actor + 0xA9C)) = 1;
    (*(int *)((char *)actor + 0xAA0)) = -1;
    __vec_new((int) (((void *)((signed char *)actor + 0xAE0))), 4, 0x420, (int) PaletteAnim_Ctor);
    (*(int *)((char *)actor + 0x1B8C)) = 0;
    (*(int *)((char *)actor + 0x1B94)) = 0;
    (*(signed char *)((char *)actor + 0x1B98)) = 0;
    (*(int *)((char *)actor + 0x1BC0)) = 0;
    __vec_new((int) (((void *)((signed char *)actor + 0x1BE4))), 8, 4, (int) ActorRef_Ctor);
    DList_Init(((void *)((signed char *)actor + 0x910)));
    (*(void **)((char *)actor + 0x910)) = actor;
    DList_Init(((void *)((signed char *)actor + 0x91C)));
    (*(void **)((char *)actor + 0x91C)) = actor;
    Actor_Reset(actor);
    (*(int *)((char *)actor + 0x9A0)) = 0;
    (*(int *)((char *)actor + 0x90C)) = 0;
    (*(int *)((char *)actor + 0x8E4)) = 0;
    (*(int *)((char *)actor + 0x8E8)) = 0;
    (*(int *)((char *)actor + 0x8E0)) = 0;
    (*(int *)((char *)actor + 0x1B8C)) = 0;
    (*(int *)((char *)actor + 0x1B90)) = -1;
    (*(int *)((char *)actor + 0x1B94)) = 0;
    return actor;
}

#ifdef __cplusplus
}
#endif
