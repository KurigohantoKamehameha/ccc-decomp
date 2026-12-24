#include "game/field_scene.h"
#include "game/backlog_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bpt_funcs.h"
#include "game/chara_funcs.h"
#include "game/choice_funcs.h"
#include "game/dialog_funcs.h"
#include "game/event_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/script_task_funcs.h"
#include "game/select_funcs.h"

extern "C" FieldScene *g_FieldScene;

void FieldScene_Destroy(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene) {
        FieldScene_Unload(g_FieldScene);
        if (g_FieldScene->screenTask)
            ScriptTask_Release((ScriptTask *)g_FieldScene->screenTask);
        g_FieldScene->done = 1;
        g_FieldScene = 0;
        Chara_ReleaseCommon();
        Backlog_Destroy();
        Dialog_Destroy();
        Event_CloseCurrent();
        Field_ReleaseLevel();
        Field_ReleaseResident();
        BgField_Destroy();
        Select_Close();
        Choice_Close();
        FieldAsset_Clear();
        Bpt_Delete();
        FieldScene_DestroyStub();
    }
}
