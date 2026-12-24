#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/chara_ids.h"

extern "C" {
typedef struct Record
{
    void *model, *resource;
} Record;

typedef struct Holder
{
    char pad[8];
    Record *record;
} Holder;

typedef struct Unit
{
    char pad[0x3F0];
    int state;
    char gap[0x4E8];
    Holder *holder;
} Unit;

void BattleUnit_RelocateModels(BattleUnit *unit)
{
    if (unit->actor) {
        Model_Relocate((Model *)(&((Unit *)unit->actor)->state));
        if (((Unit *)unit->actor)->holder->record->resource)
            MotionPak_Relocate((MotionPak *)(((Unit *)unit->actor)->holder->record->resource));
    }
    if (unit->camBank)
        CamBank_Relocate((CamBank *)unit->camBank);
    if (unit->prop) {
        Model_Relocate((Model *)(*(void **)((Record *)unit->prop)->model));
        if (unit->kind == CHARA_KIARA)
            UvAnimData_Relocate((UvAnimData *)((char *)((Record *)unit->prop)->model + 0x24));
        Record *r = (Record *)unit->prop;
        if (*(unsigned int *)((char *)r + 4))
            MotionPak_Relocate((MotionPak *)r->resource);
    }
}
}
