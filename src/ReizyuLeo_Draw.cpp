#include "game/funcs.h"
#include "game/protos.h"
#include "game/reizyu.h"
extern "C" void ReizyuLeo_Draw(ReizyuLeo* s){ Layout_Draw(((char *)&s->layout)); }
