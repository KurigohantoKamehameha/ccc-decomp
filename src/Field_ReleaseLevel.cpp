#include "game/field_funcs.h"

void Field_ReleaseLevel(void)
{
    Field_ReleaseLevelData();
    Field_ReleaseLevelPak();
}
