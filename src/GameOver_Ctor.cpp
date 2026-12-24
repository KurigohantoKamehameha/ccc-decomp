#include "game/funcs.h"
#include "game/protos.h"
#include "game/game_over.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void * PopupDialog_CtorEx(void *, int, int);
extern M2C_UNK GameOver_vtable;

void *GameOver_Ctor(GameOver *arg0) {
    List_Init(arg0, 0);
    arg0->vtable = &GameOver_vtable;
    PopupDialog_CtorEx(((void *)((char *)&arg0->dialog)), 3, 1);
    FileBuf_Ctor(((void *)((char *)&arg0->text)));
    arg0->mob = 0;
    arg0->flags = 0;
    arg0->result = 0;
    arg0->f58 = 0;
    arg0->loadStep = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
