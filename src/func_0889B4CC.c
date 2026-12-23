#include "game/funcs.h"
typedef struct { char pad[0x14C]; char sequence[0x10]; int mode; } State;
typedef struct { char pad[0x48]; char *task; } Resource;
extern Resource *D_08A29B10;
extern const char D_089B8ED8[1];
extern void SaveMenu_SetPhase(void *,int);
extern void func_08914454(void *,int);
extern int func_08914714(Resource *);
extern int func_089153CC(void *,void *);
extern void SaveMenu_SetState(void *,const char *,void *);
void func_0889B4CC(State *s)
{
    switch (s->mode) {
    case 0:
        SaveMenu_SetPhase(s->sequence, 1);
        func_08914454(D_08A29B10->task, 3);
        break;
    case 1:
        if (!func_08914714(D_08A29B10)) {
            if (!func_089153CC(D_08A29B10->task + 0x48, 0))
                Flag_Set(0x7B, 1);
            SaveMenu_SetPhase(s->sequence, 2);
        }
        break;
    case 2:
        SaveMenu_SetState(s->sequence, D_089B8ED8, 0);
        break;
    }
}
