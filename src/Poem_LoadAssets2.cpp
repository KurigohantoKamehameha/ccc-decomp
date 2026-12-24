#include "game/screen_state.h"
#include "game/poem_task.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/poem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/poem_task_funcs.h"

extern "C" {
struct P2 {
    int a, b;
};
extern struct P2 g_PoemPos;
extern char D_089BD5F0[1], D_089BD60C[1], D_089BD628[1], D_089BD648[1];
extern const ScreenStateFunc D_089BD5D8;
extern const ScreenStateFunc D_089BD5C8;

void Poem_LoadAssets2(PoemTask *poemTask)
{
    if (poemTask->step == 0) {
        g_PoemPos.a = 0;
        g_PoemPos.b = 0;
        if (!LayoutRes_Load(D_089BD5F0, 0x410, (void *)1) || !ResTable_Add(D_089BD60C, 0x41A) ||
            !TexBank_Load(D_089BD628, 399, 0)) {
            PoemTask_SetState((ScreenState *)poemTask->state, D_089BD5D8, 0);
        } else {
            poemTask->effectPack = (int)File_Load(D_089BD648, 0, 0, -1, 0, 0);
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
