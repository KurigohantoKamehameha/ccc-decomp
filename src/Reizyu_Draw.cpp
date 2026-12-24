#include "game/funcs.h"
#include "game/protos.h"
#include "game/reizyu.h"
extern "C" void Reizyu_Draw(Reizyu* s){ Layout_Draw(((char *)&s->layout)); }
