extern "C" {
typedef unsigned int undefined4;
undefined4 Day_GetRound(void);

undefined4 DayResult_GetCharaFaces(undefined4 param_1, undefined4 *param_2, undefined4 *param_3)
{
    int new_var;
    Day_GetRound();
    new_var = 0;
    if (param_2 != ((undefined4 *)0x0)) {
        *param_2 = 0xffffffff;
    }
    if (param_3 != ((undefined4 *)0x0)) {
        *param_3 = 0xffffffff;
    }
    return new_var;
}
}
