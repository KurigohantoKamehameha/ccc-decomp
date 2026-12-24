#include "game/uv_anim_data.h"
#include "game/anim_timing.h"
extern "C" AnimTiming *File_Load(void *, int, int, int, int, int);
extern "C" void UvAnimData_Relocate(UvAnimData *);

extern "C" void UvAnimData_LoadFileMode4(UvAnimData *uvAnimData, char *src)
{
    uvAnimData->data = (void *)(File_Load(src, 4, 0, -1, 0, 0));
    UvAnimData_Relocate(uvAnimData);
}
