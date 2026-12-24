#include "game/funcs.h"
#include "game/save.h"
#include "game/game_flags.h"
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
int Event_IsActive(void);

void DungeonHud_DrawMessage(void *arg0)
{
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) && (M2C_FIELD(arg0, s32 *, 0x26A4) != 0) && (Event_IsActive() == 0)) {
        PopupDialog_Draw(((void *)((s8 *)arg0 + 0x14C0)));
    }
}

#ifdef __cplusplus
}
#endif
