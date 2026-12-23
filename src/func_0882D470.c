#include "game/funcs.h"
#include "game/protos.h"
typedef struct { char pad[0x48]; unsigned int flags; char gap4C[0x3A8]; int id; char gap3F8[0x18]; int frame; } EventCamera;
typedef struct { int blocks[10][2]; int final; } Entry;
typedef struct { char pad[0x8B4]; Entry entries[1]; } Table;
typedef struct { char pad[0x360]; Table *table; } Battle;
extern void func_0882D538(EventCamera *, int);
extern void func_08832138(EventCamera *);
void func_0882D470(EventCamera *s, int id)
{
    Battle *b;
    if (id >= 0 && id < 0x642) {
        unsigned int flags = s->flags;
        Entry local;
        s->id = id;
        s->flags = flags | 0x20;
        s->frame = 0;
        b = Battle_Get();
        if (b) {
            local = b->table->entries[id];
            func_0882D538(s, local.blocks[0][0]);
            func_08832138(s);
        }
    }
}
