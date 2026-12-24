#include "game/uv_anim_data.h"
#include "game/funcs.h"
struct K { float f0; float f4; };

extern "C" void UvAnimData_Release(UvAnimData* c){ if (((K *)c->data)) { File_Free((int)((K *)c->data)); c->data = (void *)0; } }
