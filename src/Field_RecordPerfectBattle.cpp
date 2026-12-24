#include "game/field_funcs.h"
#include "game/flag_funcs.h"
#include "game/var_funcs.h"
#include "game/story_flags.h"
#include "game/story_vars.h"

struct S1;

struct S1 {
    char pad0[0x8];
    int perfectFlags;
};

void Field_RecordPerfectBattle(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if ((p0->perfectFlags & 0x1) == 0) {
        return;
    }
    int r0 = Var_Get(VAR_STORY_PROGRESS);
    if (r0 != 0x83E) {
        return;
    }
    Flag_Set(FLAG_PERFECT_BATTLE, 0x1);
    return;
}
