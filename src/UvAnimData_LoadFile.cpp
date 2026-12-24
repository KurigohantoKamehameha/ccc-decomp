#include "game/uv_anim_data.h"
#include "game/anim_timing.h"
#include "game/file_funcs.h"
#include "game/uv_anim_data_funcs.h"

void UvAnimData_LoadFile(UvAnimData *uvAnimData, char *src)
{
    uvAnimData->data = (void *)(File_Load(src, 0, 0, -1, 0, 0));
    UvAnimData_Relocate(uvAnimData);
}
