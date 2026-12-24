struct DayResult;
extern "C" {

unsigned int Day_GetRound(void);

unsigned int DayResult_GetCharaFaces(DayResult *dayResult, unsigned int *param_2, unsigned int *param_3)
{
    int new_var;
    Day_GetRound();
    new_var = 0;
    if (param_2 != (unsigned int *)0x0) {
        *param_2 = 0xffffffff;
    }
    if (param_3 != (unsigned int *)0x0) {
        *param_3 = 0xffffffff;
    }
    return new_var;
}
}
