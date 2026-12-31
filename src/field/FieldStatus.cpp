#include "game/addr.h"
#include "game/field_status_funcs.h"
#include "game/status_list_funcs.h"
#include "game/field_status.h"

void FieldStatus_Init(void)
{
    StatusList_Create();
}

void FieldStatus_Exit(void)
{
    StatusList_Destroy();
}

void FieldStatus_Add(Addr owner, int type, int a2, int a3)
{
    switch (type) {
    case FIELD_STATUS_POISON:
        StatusList_Add(owner, type, 0x12C, 0x1000);
        break;
    case FIELD_STATUS_STUN:
        StatusList_Add(owner, type, 0x12C, 0x2000);
        break;
    case 0x64:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x1);
        break;
    case 0x65:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x2);
        break;
    case 0x66:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x4);
        break;
    case 0x67:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x8);
        break;
    case 0x68:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x10);
        break;
    case 0x69:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x20);
        break;
    case 0x6A:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x40);
        break;
    case 0x6B:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x80);
        break;
    case 0x6C:
        StatusList_Add(owner, type, (Addr)FieldStatus_GetDuration((void *)0xE10, a2, a3), 0x100);
        break;
    case 0x6E:
        StatusList_Add(owner, type, -1, 0x200);
        break;
    case 0x6F:
        StatusList_Add(owner, type, -1, 0x400);
        break;
    case 0x70:
        StatusList_Add(owner, type, -1, 0x800);
        break;
    }
}

void FieldStatus_Update(void)
{
    StatusList_Update();
}

void *FieldStatus_GetDuration(void *p, int arg1, int arg2)
{
    return p;
}

int FieldStatus_IsKnownType(int type)
{
    switch (type) {
    case FIELD_STATUS_POISON:
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 110:
    case 111:
    case 112:
        return 1;
    }
    return 0;
}

int FieldStatus_GetFlags(void)
{
    return StatusList_GetFlags();
}

void FieldStatus_Remove(int type)
{
    StatusList_RemoveByKey(type);
}
