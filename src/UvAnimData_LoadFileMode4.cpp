#include "game/uv_anim_data.h"
struct K { float frameCount; float frameTime; };

extern "C" K* File_Load(void*, int, int, int, int, int);
extern "C" void UvAnimData_Relocate(UvAnimData*);
extern "C" void UvAnimData_LoadFileMode4(UvAnimData* c, void* src){ c->data = (void *)(File_Load(src, 4, 0, -1, 0, 0)); UvAnimData_Relocate(c); }
