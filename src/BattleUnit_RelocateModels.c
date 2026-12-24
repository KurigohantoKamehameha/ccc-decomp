#include "game/battle_unit.h"

typedef struct { void *f0,*resource; } Record;
typedef struct { char pad[8]; Record *record; } Holder;
typedef struct { char pad[0x3F0]; int state; char gap[0x4E8]; Holder *holder; } Unit;
extern void Model_Relocate(void *);
extern void MotionPak_Relocate(void *);
extern void CamBank_Relocate(void *);
extern void UvAnimData_Relocate(void *);
void BattleUnit_RelocateModels(BattleUnit *s)
{
    if (s->actor) {
        Model_Relocate(&((Unit *)s->actor)->state);
        if (((Unit *)s->actor)->holder->record->resource)
            MotionPak_Relocate(((Unit *)s->actor)->holder->record->resource);
    }
    if (s->camBank)
        CamBank_Relocate((void *)s->camBank);
    if (s->prop) {
        Model_Relocate(*(void **)((Record *)s->prop)->f0);
        if (s->kind == 0x28)
            UvAnimData_Relocate((char *)((Record *)s->prop)->f0 + 0x24);
        Record *r = (Record *)s->prop;
        if (*(unsigned int *)((char *)r + 4))
            MotionPak_Relocate(r->resource);
    }
}
