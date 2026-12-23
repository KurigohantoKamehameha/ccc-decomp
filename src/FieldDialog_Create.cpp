#include "game/funcs.h"
struct T { char b[0x180]; };
extern "C" struct T *g_FieldDialog;
extern "C" void FieldDialog_Ctor(struct T *);
extern "C" bool FieldDialog_Create(void){ if (!g_FieldDialog) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x180); if (p) { FieldDialog_Ctor(p); r = p; } g_FieldDialog = r; } return g_FieldDialog != 0; }
