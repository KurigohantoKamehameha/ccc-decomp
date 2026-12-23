#include "game/field_dialog.h"

extern "C" void func_08874300(void*);
extern "C" void FieldDialog_Update(FieldDialog* s){ func_08874300(s->popup); }
