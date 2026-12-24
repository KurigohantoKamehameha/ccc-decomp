extern "C" {
extern int g_DayResult;
void DayResult_SetState(int param_1, unsigned int param_2);
void Task_SetEnabled(int param_1, unsigned char param_2);

void DayResult_Finish(void)

{
    if (g_DayResult != 0) {
        Task_SetEnabled(g_DayResult, 1);
        DayResult_SetState(g_DayResult, 1);
        *(unsigned int *)(g_DayResult + 0xa0) = *(unsigned int *)(g_DayResult + 0xa0) & 0xfffffffc;
    }
    return;
}
}
