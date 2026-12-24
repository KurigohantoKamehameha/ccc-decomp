#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/if_model_globals.h"

extern "C" {
extern char s_pack_s_pak[1];

void IfModel_Unload(IfModel *model)
{
    char buf[256];
    LayoutRes_Unload(0x44);
    TexBank_Free(0x10C);
    ResTable_Remove(0x1C);
    if (model->mob)
        Mob_Delete((Mob *)model->mob);
    sprintf(buf, s_pack_s_pak, g_IfModelNames[model->modelId]);
    Pak_Release((int)buf);
}
}
