#include "game/funcs.h"
#include "game/event_model.h"
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);

extern "C" void EventModel_Release(EventModel *eventModel)
{
    LayoutRes_Unload(eventModel->layoutRes);
    TexBank_Free(eventModel->texBank);
    ResTable_Remove(eventModel->resTable);
    if (((int)eventModel->obj) == 0) {
        return;
    }
    Mob_Delete(((int)eventModel->obj));
    return;
}
