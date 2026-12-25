#include "game/field_scene.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/area_funcs.h"
#include "game/field_funcs.h"

extern "C" {
void Field_ReleaseLevelIfChanged(void)
{
    int areaId = ((FieldScene *)Field_Get())->areaId;
    struct BgField *bgField = (BgField *)BgField_Get();
    int id = areaId;
    if (Area_IsDungeon(areaId) || Area_UsesDungeonPaks(id)) {
        if (bgField) {
            int level = bgField->dungeonLevel;
            if (level == -1) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            } else if (level != Area_GetChapter(id)) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            }
        }
    } else {
        bgField = (BgField *)BgField_Get();
        if (bgField) {
            int level = bgField->fieldLevel;
            if (level == -1) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            } else if (level != Area_GetPakKind(areaId)) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            }
        }
    }
}
}
