#include "game/battle_unit.h"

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

extern void Model_Relocate(void *);
extern void MotionPak_Relocate(void *);
extern void CamBank_Relocate(void *);
extern void UvAnimData_Relocate(void *);

void BattleUnit_RelocateModels(BattleUnit *unit)
{
    if (unit->actor) {
        Model_Relocate(&((Unit *)unit->actor)->state);
        if (((Unit *)unit->actor)->holder->record->resource)
            MotionPak_Relocate(((Unit *)unit->actor)->holder->record->resource);
    }
    if (unit->camBank)
        CamBank_Relocate((void *)unit->camBank);
    if (unit->prop) {
        Model_Relocate(*(void **)((Record *)unit->prop)->model);
        if (unit->kind == 0x28)
            UvAnimData_Relocate((char *)((Record *)unit->prop)->model + 0x24);
        Record *r = (Record *)unit->prop;
        if (*(unsigned int *)((char *)r + 4))
            MotionPak_Relocate(r->resource);
    }
}
}
