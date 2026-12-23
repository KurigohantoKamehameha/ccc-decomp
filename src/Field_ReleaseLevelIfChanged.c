#include "game/field_scene.h"

struct BG { char p[0x1A4]; int f1A4; int f1A8; };
struct FieldScene *Field_Get(void); struct BG *BgField_Get(void); int Area_IsDungeon(int); int func_0896B24C(int); int Area_GetPakKind(int); int Area_GetChapter(int); void Field_ReleaseLevelData(void); void Field_ReleaseLevelPak(void);
void Field_ReleaseLevelIfChanged(void){ int k = Field_Get()->f50; struct BG *bg = BgField_Get(); int id = k; if (Area_IsDungeon(k) || func_0896B24C(id)) { if (bg) { int v = bg->f1A4; if (v == -1) { Field_ReleaseLevelData(); Field_ReleaseLevelPak(); } else if (v != Area_GetChapter(id)) { Field_ReleaseLevelData(); Field_ReleaseLevelPak(); } } } else { bg = BgField_Get(); if (bg) { int v = bg->f1A8; if (v == -1) { Field_ReleaseLevelData(); Field_ReleaseLevelPak(); } else if (v != Area_GetPakKind(k)) { Field_ReleaseLevelData(); Field_ReleaseLevelPak(); } } } }
