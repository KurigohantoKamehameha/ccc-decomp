#include "game/backlog_funcs.h"
#include "game/field_funcs.h"

int Backlog_IsShown(int arg0)
{
    return Field_HasFlag(128);
}
