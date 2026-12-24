#include "game/dungeon_map.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"

extern "C" {
struct Slot {
    int state;
    char a;
    char b;
    char pad0[0x12];
    int id;
};

void BgField_InitParts(BgField *bgField)
{
    if (((DungeonMap *)bgField->map)) {
        int n = DesignData_GetPartCount((DesignData *)(((DungeonMap *)bgField->map)->design));
        Slot *t = ((Slot *)((DungeonMap *)bgField->map)->entries);
        for (int i = 0; i < n; i++) {
            t[i].id = (int)DesignData_GetPart((DesignData *)(((DungeonMap *)bgField->map)->design), i);
            t[i].state = 0;
            t[i].a = 0;
            t[i].b = 0;
        }
    }
}
}
