#include "game/funcs.h"
typedef struct { char pad[0x14C]; char sequence[0x10]; int mode; } State;
typedef struct { char pad[0x48]; char *task; } Resource;
extern Resource *g_SystemDialog;
extern const char SaveMenu_Finish_method[1];
extern void SaveMenu_SetPhase(void *,int);
extern void SaveDialogTask_Request(void *,int);
extern int SystemDialog_IsBusy(Resource *);
extern int SaveDialog_GetMode(void *,void *);
extern void SaveMenu_SetState(void *,const char *,void *);
void SaveMenu_UpdateAutoSave(State *s)
{
    switch (s->mode) {
    case 0:
        SaveMenu_SetPhase(s->sequence, 1);
        SaveDialogTask_Request(g_SystemDialog->task, 3);
        break;
    case 1:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            if (!SaveDialog_GetMode(g_SystemDialog->task + 0x48, 0))
                Flag_Set(0x7B, 1);
            SaveMenu_SetPhase(s->sequence, 2);
        }
        break;
    case 2:
        SaveMenu_SetState(s->sequence, SaveMenu_Finish_method, 0);
        break;
    }
}
