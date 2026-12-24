#include "game/save.h"
#include "game/flag_funcs.h"
#include "game/sg_entry_funcs.h"

extern "C" {
int SgEntry_IsUnlocked(int k)
{
    switch (k) {
    case 0:
        return Flag_Get(0x2B) != 0;
    case 1:
        return Flag_Get(0x2C) != 0;
    case 2:
        return Flag_Get(0x2D) != 0;
    case 3:
        return Flag_Get(0x2E) != 0;
    case 4:
        return Flag_Get(0x30) != 0;
    case 5:
        return Flag_Get(0x2F) != 0;
    case 6:
        switch (g_Save.chosenServantId) {
        case 0x11:
            return Flag_Get(0x36) != 0;
        case 0x12:
            return Flag_Get(0x37) != 0;
        case 0x13:
            return Flag_Get(0x38) != 0;
        case 0x14:
            return Flag_Get(0x39) != 0;
        }
    case 7:
        return Flag_Get(0x33) != 0;
    case 8:
        return Flag_Get(0x34) != 0;
    }
    return 0;
}
}
