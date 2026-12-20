#include "game/funcs.h"
#include "game/protos.h"
extern void func_088B988C(int);
void *func_088B9964(int id, void *ptr, unsigned char reset, unsigned char load)
{
    void *res = LayoutRes_Get(id, load != 0);
    if (!res)
        return 0;
    if (reset == 1)
        func_088B988C(id);
    Mob_SetFrame(res, ptr);
    return res;
}
