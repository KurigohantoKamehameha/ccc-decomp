#include "game/funcs.h"
#include "game/game_camera.h"
extern "C" char GameCamera_vtable[1];
extern "C" void func_0882C17C(void *);
extern "C" void Camera_Dtor(void *, int);
extern "C" void GameCamera_Dtor(struct GameCamera *t, int f){ if (t) { t->vtable = (void *)GameCamera_vtable; func_0882C17C(t); Camera_Dtor(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
