#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
extern char s_select_base_add[1], NameEntry_UpdateGender_method[1];
void NameEntry_SetPhase(void *, int);
void NameEntry_SetState(void *, void *, int);
typedef struct O { char p[0x60]; Layout lay; char padC0[0x1E8]; char f2A8[0x10]; int state; } O;
void NameEntry_UpdateOpen(O *o)
{
    switch (o->state) {
    case 0:
        Layout_ShowPartNamed(&o->lay, s_select_base_add, 0);
        Layout_PlayMotion(&o->lay, 0, 0, 0);
        NameEntry_SetPhase(o->f2A8, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->lay) == 1)
            NameEntry_SetState(o->f2A8, NameEntry_UpdateGender_method, 0);
        break;
    }
}
