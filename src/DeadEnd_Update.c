#include "game/save.h"

typedef struct St { unsigned char a; unsigned char on; } St;
typedef struct O { char p[0xA0]; char mA0[0x14]; St st; char pB6[0xC0 - 0xB6]; int mode; } O;
extern void DeadEnd_CallState(void *, O *);
extern void DeadEnd_Close(void);
extern int GameFlow_Get(void);
extern void GameFlow_RequestNext(int);
void DeadEnd_Update(O *o)
{
    St *s;
    DeadEnd_CallState(o->mA0, o);
    s = &o->st;
    if (s->on == 1) {
        DeadEnd_Close();
        if (o->mode == 0 || o->mode == 1 || o->mode == 2) {
            g_GameState.flags |= 0x40000000;
            GameFlow_RequestNext(GameFlow_Get());
        }
    }
}
