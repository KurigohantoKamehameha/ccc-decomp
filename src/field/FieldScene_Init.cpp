#include "game/stl.h"
#include "game/screen_fx_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/treasure_funcs.h"
#include "game/dialog_funcs.h"
#include "game/choice_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/select_funcs.h"
#include "game/backlog_funcs.h"
#include "game/chara_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bpt_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
struct Item;

struct FieldScene {
    int f0;
    List<Item *> l;
    char p8[0x54 - 8];
    int pointTable;
    int pointNames;
    char p5C[0x1EC - 0x5C];
    int f1EC;
};

void FieldScene_Init(FieldScene *fieldScene)
{
    Choice_Open();
    Select_Open();
    Bpt_Create();
    fieldScene->pointTable = 0;
    fieldScene->pointNames = 0;
    BgField_Create();
    FieldTrigger_Init();
    FieldAsset_InitCollisions();
    FieldAsset_DestroyProps();
    Treasure_Init();
    Dialog_Create();
    Backlog_Create();
    ScreenFx_Reset();
    Chara_InitCommon();
    for (int i = 0; i < (int)fieldScene->l.size(); i++)
        Task_SetEnabled((Task *)Task_GetChild((Task *)fieldScene, i), 0);
    fieldScene->f1EC = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)fieldScene);
    Task_SetPriority((Task *)fieldScene, 3);
}
