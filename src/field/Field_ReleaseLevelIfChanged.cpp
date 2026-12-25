#include "game/field_scene.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/area_funcs.h"

extern "C" {
struct FieldScene *Field_Get(void);
void Field_ReleaseLevelData(void);
void Field_ReleaseLevelPak(void);

void Field_ReleaseLevelIfChanged(void)
{
    int k = Field_Get()->areaId;
    struct BgField *bg = (BgField *)BgField_Get();
    int id = k;
    if (Area_IsDungeon(k) || Area_UsesDungeonPaks(id)) {
        if (bg) {
            int v = bg->dungeonLevel;
            if (v == -1) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            } else if (v != Area_GetChapter(id)) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            }
        }
    } else {
        bg = (BgField *)BgField_Get();
        if (bg) {
            int v = bg->fieldLevel;
            if (v == -1) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            } else if (v != Area_GetPakKind(k)) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            }
        }
    }
}
}
