#include "game/save_data_funcs.h"

struct S1;

struct S1 {
    char pad0[0x4];
    int language;
    int buttonSwap;
    int graphicsThread;
    int accessThread;
    int fontThread;
    int soundThread;
};

void SaveData_SetSystemParams(int p0, Param *param)
{
    S1 *p1 = (S1 *)param;
    p1->language = 0;
    p1->buttonSwap = 0;
    p1->graphicsThread = 0x12;
    p1->accessThread = 0x14;
    p1->fontThread = 0x13;
    p1->soundThread = 0x11;
}
