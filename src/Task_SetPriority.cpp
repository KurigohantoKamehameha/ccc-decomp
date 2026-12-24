extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef s32 M2C_UNK;
M2C_UNK Task_UpdatePriorityMask(void *, s32, s32);

void Task_SetPriority(void *arg0, s32 arg1)
{
    s32 var_a1;
    s32 var_s3;
    void *temp_s1;
    void *var_s2;
    arg0 = arg0;
    var_a1 = 0;
    temp_s1 = arg0;
    do {
        *((s32 *)(((s8 *)arg0) + 0x28)) = arg1;
        var_a1 += 1;
        arg0 = (void *)(((s8 *)arg0) + 8);
    } while (var_a1 < 2);
    var_s3 = 0;
    var_s2 = temp_s1;
    do {
        Task_UpdatePriorityMask(temp_s1, arg1, ((*((u8 *)(((s8 *)var_s2) + 0x15))) | (arg1 == var_s3)) != 0);
        var_s3 += 1;
        var_s2 = (void *)(((s8 *)var_s2) + 2);
        if (!var_s2) {
        }
    } while (var_s3 < 8);
}
}
