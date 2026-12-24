#include "game/actor_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/model_funcs.h"
#include "game/script_context_funcs.h"
#include "game/script_task_funcs.h"
#include "game/chara_globals.h"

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

void Chara_ReleaseCommon(void)
{
    if (((C *)g_CharaTask)) {
        Model_Unload((Model *)((char *)&g_CommonModelB));
        Model_Unload((Model *)((char *)&g_CommonModelA));
        ActorMgr_ClearHiddenRequests();
        ActorMgr_ReleaseActors();
        ScriptTask_Release((ScriptTask *)((C *)g_CharaTask));
        delete ((C *)g_CharaTask);
        g_CharaTask = 0;
    }
    CharaData_FreeAll();
    ScriptContext_SetActor(0);
}
