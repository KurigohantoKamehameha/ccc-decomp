#include "game/asset_selection.h"
#include "game/sg_entry_funcs.h"

AssetSelection *SgEntry_Ctor(AssetSelection *selection)
{
    selection->group = -1;
    selection->level = 0;
    selection->value = 0;
    selection->unlocked = 0;
    selection->cleared = 0;
    return selection;
}
