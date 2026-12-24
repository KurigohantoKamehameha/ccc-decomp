#include "game/funcs.h"
#include "game/event_model.h"
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);

extern "C" void EventModel_Release(EventModel *p0)
{
    LayoutRes_Unload(p0->layoutRes);
    TexBank_Free(p0->texBank);
    ResTable_Remove(p0->resTable);
    if (((int)p0->obj) == 0) {
        return;
    }
    Mob_Delete(((int)p0->obj));
    return;
}
