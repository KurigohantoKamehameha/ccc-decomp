#include "game/layout.h"
#include "game/popup_dialog.h"

extern "C" {
extern void FileBuf_Ctor(PopupDialog *);
extern void Layout_Init(Layout *);
extern void Layout_Ctor(Layout *);
extern void FileRef_Set(PopupDialog *, int, int);
extern int g_DialogText, g_DialogTextSize;
extern void PopupDialog_SetNoPause(PopupDialog *, int), PopupDialog_SetMode(PopupDialog *, int);

PopupDialog *PopupDialog_CtorEx(PopupDialog *self, int mode, int arg)
{
    int i;
    PopupDialog *p;
    FileBuf_Ctor(self);
    Layout_Init(&self->layout);
    Layout_Ctor(&self->indicator);
    self->offset.x = 0;
    self->offset.y = 0;
    self->noPause = 0;
    self->mode = -1;
    self->state = 0;
    self->choice = -1;
    self->yesSound = 3;
    self->noSound = -1;
    self->fade = 0;
    self->layer = 1;
    self->icon1 = -1;
    self->icon2 = -1;
    self->hideDim = 0;
    self->motionStarted = 0;
    i = 0;
    p = self;
    do {
        p->messages[0] = 0;
        ++i;
        p = (PopupDialog *)((char *)p + 4);
    } while (i < 6);
    FileRef_Set(self, g_DialogText, g_DialogTextSize);
    PopupDialog_SetNoPause(self, arg);
    PopupDialog_SetMode(self, mode);
    return self;
}
}
