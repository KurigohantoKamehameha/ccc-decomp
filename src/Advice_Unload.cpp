#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

void Advice_Unload(Advice *advice)
{
    LayoutRes_Unload(0x46);
    TexBank_Free(0x10A);
    ResTable_Remove(0x1E);
    if ((*(int *)&advice->mob) == 0) {
        return;
    }
    Mob_Delete((Mob *)(*(int *)&advice->mob));
}
