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
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
extern int g_DungeonHud;
void DungeonHud_DrawWorldNumber(float param_1, undefined4 param_2, float *param_3, undefined4 param_4, size_t param_5,
    int param_6, undefined4 param_7, void *param_8, int param_9);

void DungeonHud_DrawNumberAt(float param_1, float *param_2, undefined4 param_3, size_t param_4, int param_5,
    undefined4 param_6, void *param_7, int param_8)

{
    if (g_DungeonHud != 0) {
        DungeonHud_DrawWorldNumber(
            param_1, g_DungeonHud, param_2, param_3, param_4, param_5, param_6, param_7, param_8);
    }
    return;
}
