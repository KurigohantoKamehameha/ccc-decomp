typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned short word;
typedef unsigned int dword;
extern int g_DayResult;
void DayResult_SetState(int param_1, undefined4 param_2);
void Task_SetEnabled(int param_1, undefined1 param_2);

void DayResult_Finish(void)

{
    if (g_DayResult != 0) {
        Task_SetEnabled(g_DayResult, 1);
        DayResult_SetState(g_DayResult, 1);
        *(uint *)(g_DayResult + 0xa0) = *(uint *)(g_DayResult + 0xa0) & 0xfffffffc;
    }
    return;
}
