#include "game/field_funcs.h"

void Field_ReleaseResident(void)
{
    Field_ReleaseResidentData();
    Field_ReleaseResidentPak();
}
