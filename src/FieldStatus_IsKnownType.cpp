#include "game/field_status_funcs.h"

extern "C" {
int FieldStatus_IsKnownType(int a)
{
    switch (a) {
    case 3:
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
}
