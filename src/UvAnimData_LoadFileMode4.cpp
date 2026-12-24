#include "game/uv_anim_data.h"
#include "game/anim_timing.h"
#include "game/file_funcs.h"
#include "game/uv_anim_data_funcs.h"

void UvAnimData_LoadFileMode4(UvAnimData *uvAnimData, char *src)
{
    uvAnimData->data = (void *)(File_Load(src, 4, 0, -1, 0, 0));
    UvAnimData_Relocate(uvAnimData);
}
