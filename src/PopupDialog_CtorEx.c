#include "game/layout.h"

typedef struct {
    char task[0x10]; Layout layout; Layout extra;
    float x, y;
    char padD8[8];
    int values[6];
    int fF8, fFC, f100, f104, f108, f10C;
    float f110;
    int f114, f118, f11C;
    unsigned char f120, f121;
} State;
extern void FileBuf_Ctor(State *);
extern void Layout_Init(Layout *);
extern void Layout_Ctor(Layout *);
extern void FileRef_Set(State *, int, int);
extern int g_DialogText, g_DialogTextSize;
extern void PopupDialog_SetNoPause(State *, int), PopupDialog_SetMode(State *, int);
State *PopupDialog_CtorEx(State *self, int mode, int arg)
{
    int i;
    State *p;
    FileBuf_Ctor(self);
    Layout_Init(&self->layout);
    Layout_Ctor(&self->extra);
    self->x = 0;
    self->y = 0;
    self->fF8 = 0;
    self->fFC = -1;
    self->f100 = 0;
    self->f104 = -1;
    self->f108 = 3;
    self->f10C = -1;
    self->f110 = 0;
    self->f114 = 1;
    self->f118 = -1;
    self->f11C = -1;
    self->f120 = 0;
    self->f121 = 0;
    i = 0;
    p = self;
    do {
        p->values[0] = 0;
        ++i;
        p = (State *)((char *)p + 4);
    } while (i < 6);
    FileRef_Set(self, g_DialogText, g_DialogTextSize);
    PopupDialog_SetNoPause(self, arg);
    PopupDialog_SetMode(self, mode);
    return self;
}
