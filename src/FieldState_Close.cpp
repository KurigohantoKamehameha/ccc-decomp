#include "game/field_state_funcs.h"

extern "C" int FieldScene_CloseCurrent(int, int, int, int);

void FieldState_Close(int a, int b, int c, int d)
{
    FieldScene_CloseCurrent(a, b, c, d);
}
