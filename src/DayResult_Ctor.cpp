#include "game/day_result_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/day_result_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int DayResult_vtable;

void *DayResult_Ctor(void *arg0)
{
    void *temp_s1;

    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &DayResult_vtable;
    temp_s1 = ((void *)((signed char *)arg0 + 0x50));
    Surface_Ctor((Surface *)temp_s1);
    FileBuf_Ctor((FileRef *)(void *)((signed char *)arg0 + 0xB8));
    (*(int *)((char *)arg0 + 0xA0)) = 0;
    (*(int *)((char *)arg0 + 0xA4)) = 0;
    (*(int *)((char *)arg0 + 0xAC)) = 0;
    (*(int *)((char *)arg0 + 0xB4)) = 0;
    (*(int *)((char *)arg0 + 0xA8)) = -1;
    (*(int *)((char *)arg0 + 0xB0)) = 0;
    Surface_SetResource((Surface *)temp_s1, -1);
    (*(int *)((char *)arg0 + 0x74)) = 1;
    (*(int *)((char *)arg0 + 0x78)) = 0xE;
    (*(int *)((char *)arg0 + 0x88)) = 1;
    (*(int *)((char *)arg0 + 0x84)) = (int)((*(int *)((char *)arg0 + 0x84)) | D_089BB8A8);
    return arg0;
}

#ifdef __cplusplus
}
#endif
