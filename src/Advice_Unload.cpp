#include "game/funcs.h"
#include "game/advice.h"
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);

extern "C" void Advice_Unload(Advice *advice)
{
    LayoutRes_Unload(0x46);
    TexBank_Free(0x10A);
    ResTable_Remove(0x1E);
    if ((*(int *)&advice->mob) == 0) {
        return;
    }
    Mob_Delete((*(int *)&advice->mob));
}
