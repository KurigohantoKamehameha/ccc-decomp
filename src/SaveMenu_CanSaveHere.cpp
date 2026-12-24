#include "game/save_menu.h"
#include "game/field_funcs.h"
#include "game/save_menu_funcs.h"

extern "C" {
typedef struct Field
{
    char pad[0x50];
    int area;
} Field;

int SaveMenu_CanSaveHere(SaveMenu *menu)
{
    int mode = menu->mode;
    if (mode == 0 || mode == 4) {
        int area = -1;
        Field *field = (Field *)Field_Get();
        if (field) {
            area = field->area;
        }

        switch (area) {
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x23:
        case 0x25:
            return 1;
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x24:
            return 0;
        }
        return 0;
    }
    if (mode == 5) {
        int area = -1;
        Field *field = (Field *)Field_Get();
        if (field) {
            area = field->area;
        }

        switch (area) {
        case 0x3B:
        case 0x3E:
        case 0x3F:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x49:
        case 0x51:
        case 0x5A:
        case 0x5B:
        case 0x5C:
        case 0x5D:
        case 0x5E:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x6E:
        case 0x6F:
        case 0x70:
        case 0x75:
            return 1;
        }
        return 0;
    }
    return 1;
}
}
