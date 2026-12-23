#include "game/layout.h"

typedef struct Sub { char p[8]; unsigned char on; } Sub;
typedef struct O { char p[0x124]; Sub s; } O;
extern void DungeonSelect_CallState(void *, O *);
extern void FadeRect_Update(void *);
extern void PopupDialog_Update(void *);
extern void Layout_Update(Layout *);
extern void MenuIndicator_Update(void *);
extern void DungeonSelect_Detach(void);
void DungeonSelect_Update(O *o)
{
    Sub *s;
    DungeonSelect_CallState((char *)o + 0x110, o);
    FadeRect_Update((char *)o + 0x2C0);
    PopupDialog_Update((char *)o + 0x190);
    Layout_Update((char *)o + 0x50);
    Layout_Update((char *)o + 0xB0);
    MenuIndicator_Update((char *)o + 0x130);
    s = &o->s;
    if (s->on == 1) DungeonSelect_Detach();
}
