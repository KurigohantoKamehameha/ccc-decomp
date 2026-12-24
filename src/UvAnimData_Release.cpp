#include "game/uv_anim_data.h"
#include "game/funcs.h"
struct K { float frameCount; float frameTime; };

extern "C" void UvAnimData_Release(UvAnimData* c){ if (((K *)c->data)) { File_Free((int)((K *)c->data)); c->data = (void *)0; } }
