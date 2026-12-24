extern "C" {

void Task_SetEnabled(void *, int);

void DayResult_UpdateClose(void *arg0)
{
    int temp_a0;
    temp_a0 = *((int *)(((signed char *)arg0) + 0xAC));
    switch (temp_a0) {
    case 0:
        *((int *)(((signed char *)arg0) + 0xAC)) = 0xA;
        return;
        return;

    case 10:
        Task_SetEnabled(arg0, 0);
        *((int *)(((signed char *)arg0) + 0xA0)) = (int)((*((int *)(((signed char *)arg0) + 0xA0))) | 1);
    }
}
}
