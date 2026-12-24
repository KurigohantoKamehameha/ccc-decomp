#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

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
extern M2C_UNK Actor_vtable;

void *Actor_Ctor(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x1C04) = &Actor_vtable;
    M2C_FIELD(arg0, s32 *, 0xE8) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
    M2C_FIELD(arg0, s32 *, 0xF0) = 0;
    M2C_FIELD(arg0, s32 *, 0xF4) = -1;
    M2C_FIELD(arg0, s32 *, 0xF8) = 0;
    M2C_FIELD(arg0, s32 *, 0xFC) = 0;
    Script_Init((Script *)(((void *)((s8 *)arg0 + 0x100))));
    Script_Init((Script *)(((void *)((s8 *)arg0 + 0x260))));
    Model_Ctor(((void *)((s8 *)arg0 + 0x3F0)));
    CharaRotationList_Ctor(((void *)((s8 *)arg0 + 0x620)));
    LookAt_Ctor(((void *)((s8 *)arg0 + 0x630)));
    ActorCallback_Ctor(((void *)((s8 *)arg0 + 0x8C0)));
    CharaAnimPaks_Ctor(((void *)((s8 *)arg0 + 0x8D0)));
    M2C_FIELD(arg0, s32 *, 0x90C) = 0;
    ActorTextures_Ctor(((void *)((s8 *)arg0 + 0x9A4)));
    ActorTextures_Ctor(((void *)((s8 *)arg0 + 0x9C4)));
    ActorTextures_Ctor(((void *)((s8 *)arg0 + 0x9E8)));
    M2C_FIELD(arg0, s32 *, 0xA9C) = 1;
    M2C_FIELD(arg0, s32 *, 0xAA0) = -1;
    __vec_new((s32) (((void *)((s8 *)arg0 + 0xAE0))), 4, 0x420, (s32) PaletteAnim_Ctor);
    M2C_FIELD(arg0, s32 *, 0x1B8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B94) = 0;
    M2C_FIELD(arg0, s8 *, 0x1B98) = 0;
    M2C_FIELD(arg0, s32 *, 0x1BC0) = 0;
    __vec_new((s32) (((void *)((s8 *)arg0 + 0x1BE4))), 8, 4, (s32) ActorRef_Ctor);
    DList_Init(((void *)((s8 *)arg0 + 0x910)));
    M2C_FIELD(arg0, void **, 0x910) = arg0;
    DList_Init(((void *)((s8 *)arg0 + 0x91C)));
    M2C_FIELD(arg0, void **, 0x91C) = arg0;
    Actor_Reset(arg0);
    M2C_FIELD(arg0, s32 *, 0x9A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x90C) = 0;
    M2C_FIELD(arg0, s32 *, 0x8E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x8E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x8E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B90) = -1;
    M2C_FIELD(arg0, s32 *, 0x1B94) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
