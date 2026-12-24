#include "game/field_scene.h"

extern "C" FieldScene *g_FieldScene;
extern "C" int FieldScene_Unload(FieldScene *);
extern "C" int ScriptTask_Release(void *);
extern "C" void Chara_ReleaseCommon(void);
extern "C" void Backlog_Destroy(void);
extern "C" void Dialog_Destroy(void);
extern "C" void Event_CloseCurrent(void);
extern "C" void Field_ReleaseLevel(void);
extern "C" void Field_ReleaseResident(void);
extern "C" void BgField_Destroy(void);
extern "C" void Select_Close(void);
extern "C" void Choice_Close(void);
extern "C" void FieldAsset_Clear(void);
extern "C" void Bpt_Delete(void);
extern "C" void FieldScene_DestroyStub(void);

extern "C" void FieldScene_Destroy(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene) {
        FieldScene_Unload(g_FieldScene);
        if (g_FieldScene->screenTask)
            ScriptTask_Release(g_FieldScene->screenTask);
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
