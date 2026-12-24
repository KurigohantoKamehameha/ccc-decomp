struct T;
extern "C" T *g_CharaTask;
extern "C" void *Mem_New(unsigned);
extern "C" void ScriptTask_Init(T *);
extern "C" void ScriptTask_LoadFile(T *, const char *);
extern "C" void Task_SetPriority(T *, int);
extern "C" char s_chr_cmn_proc_dat_2[1], s_chr_cmn_base00_psp_Im_2[1], s_chr_cmn_base01_psp_Im_2[1], g_CommonModelA[1],
    g_CommonModelB[1], g_HiddenRequests[1];
extern "C" void Model_Load(void *, const char *, int, int);
extern "C" void DList_Init(void *);

extern "C" void Chara_InitCommon(void)
{
    if (!g_CharaTask) {
        T *r = 0;
        T *p = (T *)Mem_New(0x140);
        if (p) {
            ScriptTask_Init(p);
            r = p;
        }
        g_CharaTask = r;
        ScriptTask_LoadFile(r, s_chr_cmn_proc_dat_2);
        Task_SetPriority(g_CharaTask, 5);
        Model_Load(g_CommonModelA, s_chr_cmn_base00_psp_Im_2, 0, 0);
        Model_Load(g_CommonModelB, s_chr_cmn_base01_psp_Im_2, 0, 0);
        DList_Init(g_HiddenRequests);
    }
}
