#include "game/field_funcs.h"

extern "C" unsigned char g_FieldSkipNext;

unsigned char Field_GetSkipNext(void)
{
    return g_FieldSkipNext;
}
