extern "C" {

typedef int s32;
typedef signed char s8;
void Task_SetEnabled(void *, int);

void DayResult_UpdateClose(void *arg0)
{
    s32 temp_a0;
    temp_a0 = *((s32 *)(((s8 *)arg0) + 0xAC));
    switch (temp_a0) {
    case 0:
        *((s32 *)(((s8 *)arg0) + 0xAC)) = 0xA;
        return;
        return;

    case 10:
        Task_SetEnabled(arg0, 0);
        *((s32 *)(((s8 *)arg0) + 0xA0)) = (s32)((*((s32 *)(((s8 *)arg0) + 0xA0))) | 1);
    }
}
}
