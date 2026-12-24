#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

void Field_ReleaseSubMapPak(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_ReleaseSubMapPak((FieldMapPack *)p);
}
