#include "game/funcs.h"
#include "game/protos.h"
#include "game/mission.h"
extern "C" void Mission_Draw(Mission* s){ Layout_Draw(((char *)&s->layout)); }
