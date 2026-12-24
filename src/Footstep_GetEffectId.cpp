#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/footstep_funcs.h"

extern "C" {
typedef struct BgField
{
    int id;
} BgField;

int Footstep_GetEffectId(void)
{
    int resource = -1;
    BgField *field = (BgField *)BgField_Get();
    if (field) {
        switch (field->id) {
        case 0x6C:
            return -1;
        case 0x49:
        case 0x6E:
            resource = 0x200205A;
            break;
        case 0x3B:
        case 0x44:
        case 0x6F:
        case 0xB4:
            resource = 0x2002046;
            break;
        case 0x3C:
            resource = 0x200206E;
            break;
        case 0x9C:
        case 0x9D:
            resource = 0x222600D;
            break;
        }
        if (resource < 0) {
            switch (Area_GetChapter(field->id)) {
            case 1:
                resource = 0x200200A;
                break;
            case 2:
                resource = 0x2002014;
                break;
            case 3:
                resource = 0x200201E;
                break;
            case 4:
                resource = 0x2002028;
                break;
            case 5:
                resource = 0x2002050;
                break;
            case 6:
                resource = 0x2002032;
                break;
            case 7:
                resource = 0x200203C;
                break;
            case 8:
                resource = 0x2002064;
                break;
            }
        }
    }
    return resource;
}
}
