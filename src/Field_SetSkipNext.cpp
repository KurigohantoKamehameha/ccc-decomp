#include "game/field_funcs.h"

extern "C" unsigned char g_FieldSkipNext;

void Field_SetSkipNext(unsigned char x)
{
    g_FieldSkipNext = x;
}
