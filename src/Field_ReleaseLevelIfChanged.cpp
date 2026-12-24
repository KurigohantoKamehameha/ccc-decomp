#include "game/field_scene.h"
#include "game/bg_field.h"

extern "C" {
struct FieldScene *Field_Get(void);
struct BgField *BgField_Get(void);
int Area_IsDungeon(int);
int Area_UsesDungeonPaks(int);
int Area_GetPakKind(int);
int Area_GetChapter(int);
void Field_ReleaseLevelData(void);
void Field_ReleaseLevelPak(void);

void Field_ReleaseLevelIfChanged(void)
{
    int k = Field_Get()->areaId;
    struct BgField *bg = BgField_Get();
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
        bg = BgField_Get();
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
