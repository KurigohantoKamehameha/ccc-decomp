#include "game/funcs.h"
#include "game/event_model.h"
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);
extern "C" void EventModel_Release(EventModel* p0){ LayoutRes_Unload(p0->f54); TexBank_Free(p0->f50); ResTable_Remove(p0->f58); if (((int)p0->obj) == 0) { return; } Mob_Delete(((int)p0->obj)); return; }
