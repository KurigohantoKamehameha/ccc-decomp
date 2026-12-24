#include "game/chara_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/script_task_funcs.h"
#include "game/task_funcs.h"

struct T;
extern "C" T *g_CharaTask;
extern "C" char s_chr_cmn_proc_dat_2[1], s_chr_cmn_base00_psp_Im_2[1], s_chr_cmn_base01_psp_Im_2[1], g_CommonModelA[1],
    g_CommonModelB[1], g_HiddenRequests[1];

void Chara_InitCommon(void)
{
    if (!g_CharaTask) {
        T *r = 0;
        T *p = (T *)Mem_New(0x140);
        if (p) {
            ScriptTask_Init((ScriptTask *)p);
            r = p;
        }
        g_CharaTask = r;
        ScriptTask_LoadFile((ScriptTask *)r, s_chr_cmn_proc_dat_2);
        Task_SetPriority((Backlog *)g_CharaTask, 5);
        Model_Load((unsigned int *)g_CommonModelA, (unsigned int)s_chr_cmn_base00_psp_Im_2, 0, 0);
        Model_Load((unsigned int *)g_CommonModelB, (unsigned int)s_chr_cmn_base01_psp_Im_2, 0, 0);
        DList_Init((DListNode *)g_HiddenRequests);
    }
}
