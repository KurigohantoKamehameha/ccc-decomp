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

void *GameOver_Ctor(GameOver *over)
{
    List_Init(over, 0);
    over->vtable = &GameOver_vtable;
    PopupDialog_CtorEx(((void *)((char *)&over->dialog)), 3, 1);
    FileBuf_Ctor(((void *)((char *)&over->text)));
    over->mob = 0;
    over->flags = 0;
    over->result = 0;
    over->f58 = 0;
    over->loadStep = 0;
    return over;
}

#ifdef __cplusplus
}
#endif
