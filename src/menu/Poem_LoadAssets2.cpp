#include "game/asset_buffer.h"
#include "game/poem_globals.h"
#include "game/screen_state.h"
#include "game/poem_task.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/poem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/poem_task_funcs.h"
#include "game/poem_task_globals.h"

extern "C" {

void Poem_LoadAssets2(PoemTask *poemTask)
{
    if (poemTask->step == 0) {
        g_PoemPos.data = 0;
        g_PoemPos.size = 0;
        if (!LayoutRes_Load("interface/poem/poem_ex.dat", 0x410, (void *)1) ||
            !ResTable_Add("interface/poem/poem_ex.mob", 0x41A) ||
            !TexBank_Load("interface/poem/poem_ex_tex.txb", 399, 0)) {
            PoemTask_SetState((ScreenState *)poemTask->state, D_089BD5D8, 0);
        } else {
            poemTask->effectPack = (int)File_Load("effect/field/ef200050.efc", 0, 0, -1, 0, 0);
            EffectSystem_AddPack((int)((void *)poemTask->effectPack), 1, 0);
            if (!EffectSystem_IsOpen()) {
                EffectSystem_Open();
                poemTask->ownsEffects = 1;
            }
            PoemTask_SetState((ScreenState *)poemTask->state, D_089BD5C8, 0);
        }
    }
}
}
