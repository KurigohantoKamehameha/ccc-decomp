#include "game/event_model.h"
#include "game/event_model_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

void EventModel_Release(EventModel *eventModel)
{
    LayoutRes_Unload(eventModel->layoutRes);
    TexBank_Free(eventModel->texBank);
    ResTable_Remove(eventModel->resTable);
    if (((int)eventModel->obj) == 0) {
        return;
    }
    Mob_Delete((Mob *)eventModel->obj);
    return;
}
