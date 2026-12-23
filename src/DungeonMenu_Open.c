#include "game/funcs.h"
#include "game/protos.h"
typedef struct { char pad[0x1A0]; } State;
extern const char D_089BBA68[1];
extern State *D_08A293E8;
extern void Mob_MoveRootParts(void *, float *);
extern void Mob_SetPriority(void *, int);
extern void DungeonMenu_Ctor(State *);
extern void DungeonMenu_SetupMob(State *);
void DungeonMenu_Open(void)
{
    float pos[4];
    State *result;
    State *s;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0;
    LayoutRes_Load(D_089BBA68, 0x31, 1);
    Mob_MoveRootParts(LayoutRes_Get(0x31, 1), pos);
    Mob_SetFrame(LayoutRes_Get(0x31, 1), 25);
    Mob_SetPriority(LayoutRes_Get(0x31, 1), 5);
    result = 0;
    s = Mem_New(sizeof(State));
    if (s) {
        DungeonMenu_Ctor(s);
        result = s;
    }
    D_08A293E8 = result;
    DungeonMenu_SetupMob(result);
}
