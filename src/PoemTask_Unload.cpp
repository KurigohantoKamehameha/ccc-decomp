#include "game/screen_state.h"
#include "game/poem_task.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/poem_task_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" const ScreenStateFunc D_089BD5E0;

void PoemTask_Unload(PoemTask *poemTask)
{
    Layout_Release((Layout *)((char *)poemTask + 80));
    if (!(poemTask->ownsEffects == 0)) {
        EffectSystem_Close();
    }
    if (!(poemTask->effectPack == 0)) {
        EffectSystem_RemovePack(poemTask->effectPack);
        File_Free((void *)poemTask->effectPack);
        poemTask->effectPack = 0;
    }
    TexBank_Free(0x18F);
    ResTable_Remove(0x41A);
    LayoutRes_Unload(0x410);
    PoemTask_SetState((ScreenState *)((char *)poemTask + 176), D_089BD5E0, 0);
}
