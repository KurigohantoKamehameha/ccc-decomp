#include "game/funcs.h"
#include "game/protos.h"
#include "game/sg_dir.h"
extern "C" void SgDir_Draw(SgDir* s){ Layout_Draw(((char *)&s->layout)); }
