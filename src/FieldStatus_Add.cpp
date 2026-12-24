#include "game/field_status_funcs.h"
#include "game/status_list_funcs.h"

extern "C" {
void FieldStatus_Add(int a0, int a1, int a2, int a3)
{
    switch (a1) {
    case 3:
        StatusList_Add(a0, a1, 0x12C, 0x1000);
        break;
    case 4:
        StatusList_Add(a0, a1, 0x12C, 0x2000);
        break;
    case 0x64:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x1);
        break;
    case 0x65:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x2);
        break;
    case 0x66:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x4);
        break;
    case 0x67:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x8);
        break;
    case 0x68:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x10);
        break;
    case 0x69:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x20);
        break;
    case 0x6A:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x40);
        break;
    case 0x6B:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x80);
        break;
    case 0x6C:
        StatusList_Add(a0, a1, (int)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x100);
        break;
    case 0x6E:
        StatusList_Add(a0, a1, -1, 0x200);
        break;
    case 0x6F:
        StatusList_Add(a0, a1, -1, 0x400);
        break;
    case 0x70:
        StatusList_Add(a0, a1, -1, 0x800);
        break;
    }
}
}
