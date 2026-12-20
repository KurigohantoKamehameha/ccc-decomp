#include "game/funcs.h"
#include "game/protos.h"
typedef struct Slot { int id; char pad4[0xC]; char f10[0x44 - 0x10]; unsigned int flags; } Slot;
typedef struct Ev { int busy; char pad4[0x1C0 - 4]; void *res; } Ev;
extern unsigned int D_089BB8A4;
int func_088D6718(void *res, int a);
Slot *func_088D6790(void *res, int i);
void func_088D8B50(Ev *e, int id)
{
    if (func_088D6718(e->res, 2) > 0) {
        int i;
        for (i = 0; i < 10; i++) {
            Slot *sl0 = func_088D6790(e->res, i);
            if (sl0->id == id && sl0->id >= 0) {
                Surface_SetResource(func_088D6790(e->res, i)->f10, id << 16);
                { Slot *sl = func_088D6790(e->res, i); sl->flags &= ~D_089BB8A4; }
                break;
            }
        }
    }
}
