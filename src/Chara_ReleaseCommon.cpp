struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int f50; int r[11]; } e[5]; };
extern "C" char g_CommonModelB[1], g_CommonModelA[1];
extern "C" C *g_CharaTask;
extern "C" void Model_Unload(void *);
extern "C" void ActorMgr_ClearHiddenRequests(void);
extern "C" void ActorMgr_ReleaseActors(void);
extern "C" void ScriptTask_Release(C *);
extern "C" void CharaData_FreeAll(void);
extern "C" void ScriptContext_SetActor(int);
extern "C" void Chara_ReleaseCommon(void)
{
    if (g_CharaTask) {
        Model_Unload(g_CommonModelB);
        Model_Unload(g_CommonModelA);
        ActorMgr_ClearHiddenRequests();
        ActorMgr_ReleaseActors();
        ScriptTask_Release(g_CharaTask);
        delete g_CharaTask;
        g_CharaTask = 0;
    }
    CharaData_FreeAll();
    ScriptContext_SetActor(0);
}
