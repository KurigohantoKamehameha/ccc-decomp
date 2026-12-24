#include "game/funcs.h"
#include "game/protos.h"
#include "game/main_menu.h"
extern "C" void MainMenu_IsReturnDone(MainMenu* s){ Layout_IsMotionStop(((char *)&s->mainLayout)); }
