#include "game/field_dialog.h"

extern "C" void func_08873E34(void*);
extern "C" void FieldDialog_SetText(FieldDialog* s){ func_08873E34(s->popup); }
