#include "game/asset_selection.h"
#include "game/sg_entry_funcs.h"

extern "C" {
int SgEntry_GetTexBank(AssetSelection *entry)
{
    int index = entry->level;
    unsigned int resourceId = -1;

    if (index >= 0 && index < 4) {
        switch (entry->group) {
        case 0:
            resourceId = 0x28A;
            break;
        case 1:
            resourceId = 0x286;
            break;
        case 2:
            resourceId = 0x282;
            break;
        case 3:
            resourceId = 0x28E;
            break;
        case 4:
            resourceId = 0x276;
            break;
        case 5:
            resourceId = 0x27E;
            break;
        case 7:
            resourceId = 0x27A;
            break;
        }
        if (resourceId != -1)
            return resourceId + index;
    }
    return resourceId;
}
}
