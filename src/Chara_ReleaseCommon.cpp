#include "game/actor_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/model_funcs.h"
#include "game/script_context_funcs.h"
#include "game/script_task_funcs.h"

struct B {
    char pad[0x44];
    virtual ~B();
};

struct C : B {
    int f48;
    int f4C;

    struct E {
        int f50;
        int r[11];
    } e[5];
};

extern "C" char g_CommonModelB[1], g_CommonModelA[1];
extern "C" C *g_CharaTask;

void Chara_ReleaseCommon(void)
{
    if (g_CharaTask) {
        Model_Unload((Model *)g_CommonModelB);
        Model_Unload((Model *)g_CommonModelA);
        ActorMgr_ClearHiddenRequests();
        ActorMgr_ReleaseActors();
        ScriptTask_Release((ScriptTask *)g_CharaTask);
        delete g_CharaTask;
        g_CharaTask = 0;
    }
    CharaData_FreeAll();
    ScriptContext_SetActor(0);
}
